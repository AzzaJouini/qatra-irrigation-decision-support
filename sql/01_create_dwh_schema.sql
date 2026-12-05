-- ##################################################################################
-- DWH QATRA – DECISION SUPPORT SYSTEM FOR SMART IRRIGATION
-- ##################################################################################

-- ######################################
-- 1. DROP EXISTING TABLES (Clean Start)
-- ######################################
DROP TABLE IF EXISTS dwh.fact_irrigation;
DROP TABLE IF EXISTS dwh.dim_crop;
DROP TABLE IF EXISTS dwh.dim_farm;
DROP TABLE IF EXISTS dwh.dim_date;

-- ######################################
-- 2. CREATE DB SCHEMA
-- ######################################
DROP SCHEMA IF EXISTS dwh CASCADE;
CREATE SCHEMA dwh AUTHORIZATION postgres;

-- ######################################
-- 3. CREATION OF DIMENSION TABLES
-- ######################################

-- Table: dwh.dim_date
CREATE TABLE dwh.dim_date
(
    date_sk       SERIAL,
    full_date     DATE,
    p_day         INTEGER,
    p_month       INTEGER,
    p_year        INTEGER,
    quarter       INTEGER,
    week_number   INTEGER,
    month_name    VARCHAR(20),
    season_name   VARCHAR(20),
    CONSTRAINT pk_dim_date PRIMARY KEY (date_sk)
);

------------------------------------------------------------

-- Table: dwh.dim_crop
CREATE TABLE dwh.dim_crop
(
    crop_sk         SERIAL,
    crop_id         VARCHAR(10),
    crop_type       VARCHAR(50),
    crop_category   VARCHAR(50),
    CONSTRAINT pk_dim_crop PRIMARY KEY (crop_sk)
);

------------------------------------------------------------

-- Table: dwh.dim_farm
CREATE TABLE dwh.dim_farm
(
    farm_sk           SERIAL,
    farm_id           VARCHAR(20),
    farm_area_acres   NUMERIC(10,2),
    soil_type         VARCHAR(50),
    irrigation_type   VARCHAR(50),
    area_category     VARCHAR(20),
    CONSTRAINT pk_dim_farm PRIMARY KEY (farm_sk)
);

-- ######################################
-- 4. CREATION OF FACT TABLE
-- ######################################

-- Table: dwh.fact_irrigation
CREATE TABLE dwh.fact_irrigation
(
    date_sk                     INTEGER,
    crop_sk                     INTEGER,
    farm_sk                     INTEGER,
    yield_amount                NUMERIC(10,2),
    water_usage_volume          NUMERIC(15,2),
    fertilizer_usage            NUMERIC(10,2),
    pesticide_usage             NUMERIC(10,2),
    water_use_efficiency        NUMERIC(15,6),
    water_per_acre              NUMERIC(15,6),
    yield_per_acre              NUMERIC(15,6),
    irrigation_efficiency_score INTEGER DEFAULT -1,

    CONSTRAINT fk_date FOREIGN KEY (date_sk)  REFERENCES dwh.dim_date(date_sk),
    CONSTRAINT fk_crop FOREIGN KEY (crop_sk)  REFERENCES dwh.dim_crop(crop_sk),
    CONSTRAINT fk_farm FOREIGN KEY (farm_sk)  REFERENCES dwh.dim_farm(farm_sk)
);

-- #################### End of Schema Creation ####################
