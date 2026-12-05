<p align="center"><img src="docs/logo.png" alt="Qatra logo" width="120"></p>

# Qatra – Decision Support System for Smart Irrigation

Qatra ("drop" in Arabic) helps farmers use less water for the same harvest. It combines a **data warehouse with Power BI dashboards** (what happened?) and a **machine learning pipeline** (is this farm irrigating efficiently?), and was carried through to a startup pitch and a hardware prototype.

**Context:** Integrated project, Semester 4 (2025–2026), Licence Business Computing (BI track), Esprit School of Business.

**My role: Project Leader · CEO · Spokesperson**
- **Project leader** of the 6-person project team: planning, task split, and validation of every deliverable (data warehouse, ETL, ML, dashboards).
- **CEO** of the Qatra student company in the INJAZ entrepreneurship programme: led and coordinated a class of **35 students** organised in teams, with full decision-making authority.
- **Spokesperson:** delivered all of Qatra's pitches (**10+**), including to INJAZ and at ESB's Bal de Projets 2026.

**Stack:** Python (pandas, scikit-learn) · Talend Open Studio · PostgreSQL · Power BI · Arduino

![Power BI – water consumption](powerbi/dashboard_water_consumption.jpg)

---

## The problem

Agriculture is the most water-intensive sector in water-scarce regions like Tunisia. Irrigation often follows fixed schedules or habit, which wastes water without improving yield. Qatra answers two questions:

1. **Where does the water go?** By crop, farm size, irrigation method and season (BI layer).
2. **Which farms are efficient, and why?** Classification of irrigation efficiency (ML layer).

## Architecture

```
smart_agriculture_features.csv (5,000 farm records)
        │
        ├──► Talend ETL ──► PostgreSQL star schema ──► Power BI dashboards
        │     4 jobs          (dwh schema)               water & yield analysis
        │
        └──► Python ML pipeline ──► efficiency labels ──► classifier (Random Forest)
              EDA · encoding · scaling · PCA · clustering
```

## 1. Data warehouse (PostgreSQL star schema)

| Table | Content |
|---|---|
| `fact_irrigation` | yield, water usage, fertilizer, pesticide + derived measures: water use efficiency (yield ÷ water), water per acre, yield per acre |
| `dim_farm` | farm id, area, soil type, irrigation type, **area category** (Small < 167 ac · Medium 167–333 · Large > 333) |
| `dim_crop` | crop id, crop type, crop category (cereal, vegetable, legume, fiber, cash crop) |
| `dim_date` | full date, day, month, year, quarter, week, month name, season |

DDL: [`sql/01_create_dwh_schema.sql`](sql/01_create_dwh_schema.sql)

## 2. ETL (Talend Open Studio)

Four jobs load the warehouse ([screenshots of each job and tMap](talend/)):

| Job | What it does |
|---|---|
| `Feed_Dim_Crop` | Loads a reference list of crops and their categories |
| `Feed_Dim_Farm` | Reads the CSV, derives `area_category` from farm area |
| `Feed_Dim_Date` | Maps each growing season to a representative date (Kharif → 15 Jul, Rabi → 15 Dec, Zaid → 1 May) so Power BI can use time intelligence |
| `Feed_Fact_Irrigation` | Looks up the 3 surrogate keys, computes the derived measures and loads the fact table |

## 3. Power BI dashboards

Two report pages, filterable by quarter:

- **Water consumption:** total water and water per acre, water by crop, farm size, irrigation method, season and crop category.
- **Yield & productivity:** total yield and yield per acre, by crop, farm size, irrigation method and month.

![Power BI – yield and productivity](powerbi/dashboard_yield_productivity.jpg)

## 4. Machine learning pipeline

Notebook: [`notebooks/qatra_ml_pipeline.ipynb`](notebooks/qatra_ml_pipeline.ipynb)

1. **EDA:** 5,000 rows × 10 columns, no missing values or duplicates; distributions, outliers, correlations.
2. **Preparation:** label encoding of categorical fields, StandardScaler.
3. **PCA:** 6 components keep 75.8% of the variance.
4. **Target engineering:** the dataset has no efficiency label, so one was created by clustering. KMeans (k = 2) beat DBSCAN and Agglomerative clustering on Silhouette and Davies–Bouldin scores. The low-water / high-yield cluster is labelled *Efficient*.
5. **Classification** (80/20 stratified split):

| Model | Accuracy | Precision | Recall | F1 |
|---|---|---|---|---|
| **Random Forest (50 trees)** | **0.997** | 0.996 | 0.998 | 0.997 |
| KNN (k = 9) | 0.991 | 0.990 | 0.992 | 0.991 |
| SVM (RBF) | 0.990 | 0.979 | 1.000 | 0.990 |

> **Limitation (important):** the labels come from clustering the same features the classifiers then use, so the very high scores mostly show that the models reproduce the clustering boundary well. They are not a measure of real-world accuracy. With real farm data, the next step would be labels based on agronomic standards (e.g. water use per tonne of a given crop) and validation on unseen farms.

## 5. Product & startup

Qatra was also our Entrepreneurship (INJAZ) startup project:

- **App prototype** (UI screens): farmer dashboard with irrigation recommendations, field intelligence, farm passport, and an admin network view. See [`docs/app-prototype`](docs/app-prototype).
- **Hardware prototype:** an Arduino monitor with a DHT11 sensor, an LCD and a button. It shows temperature and humidity, and tells the farmer when to water. Code: [`hardware/qatra_monitor.ino`](hardware/qatra_monitor.ino).
- **Business:** [Business Model Canvas](business/business_model_canvas.pdf), [pitch](business/pitch.pdf), [flyer](business/flyer.pdf).
- Pitched 10+ times, including to INJAZ and at ESB's **Bal de Projets 2026**; selected for the **APII** startup pre-label programme.

| Farmer dashboard | Admin network overview |
|---|---|
| ![](docs/app-prototype/dashboard.png) | ![](docs/app-prototype/network_overview.png) |

## Repository structure

```
data/           source dataset (synthetic, 5,000 records)
sql/            warehouse DDL (PostgreSQL)
talend/         screenshots of the 4 ETL jobs and their tMaps
powerbi/        dashboard screenshots
notebooks/      ML pipeline (EDA → PCA → clustering → classification)
hardware/       Arduino prototype code
docs/           full project report (PDF), app prototype screens, logo
business/       business model canvas, pitch, flyer
```

## How to run

- **ML:** open `notebooks/qatra_ml_pipeline.ipynb` (Python 3 with pandas, numpy, matplotlib, seaborn, scikit-learn) and run all cells.
- **Warehouse:** run `sql/01_create_dwh_schema.sql` in PostgreSQL, then rebuild the 4 Talend jobs following the screenshots and the report (Phase 4).

## Team

Azza Jouini (project leader, CEO and spokesperson), Hanna Hmouda, Salsabil Ben ElHadj, Firas Ben Salem, Salah Chebbi, Raed Meddeb.
