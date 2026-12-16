-- Package qnm_apac_hull_hold_pkg: apac hull hold after the broker amends the slip
CREATE OR REPLACE PACKAGE qnm_apac_hull_hold_pkg AS
  FUNCTION is_open(p_key IN VARCHAR2) RETURN BOOLEAN;
  PROCEDURE post_amount(p_key IN VARCHAR2, p_amount IN NUMBER);
END qnm_apac_hull_hold_pkg;
/

CREATE OR REPLACE PACKAGE BODY qnm_apac_hull_hold_pkg AS
  c_max_amount CONSTANT NUMBER := 25000000;

  FUNCTION is_open(p_key IN VARCHAR2) RETURN BOOLEAN IS
    v_cnt PLS_INTEGER;
  BEGIN
    SELECT COUNT(*) INTO v_cnt FROM QNM_APAC_HULL_HOLD WHERE HOLD_NO = p_key AND STATUS_CODE = 'O';
    RETURN v_cnt > 0;
  END is_open;

  PROCEDURE post_amount(p_key IN VARCHAR2, p_amount IN NUMBER) IS
  BEGIN
    IF p_amount IS NULL OR p_amount < 0 OR p_amount > c_max_amount THEN
      RAISE_APPLICATION_ERROR(-20001, 'Amount out of range for ' || p_key);
    END IF;
    UPDATE QNM_APAC_HULL_HOLD SET GROSS_AMOUNT = NVL(GROSS_AMOUNT, 0) + p_amount WHERE HOLD_NO = p_key;
    IF SQL%ROWCOUNT = 0 THEN
      RAISE NO_DATA_FOUND;
    END IF;
  END post_amount;

  PROCEDURE adjust_0(p_key IN VARCHAR2, p_pct IN NUMBER) IS
    v_old NUMBER;
  BEGIN
    SELECT NVL(GROSS_AMOUNT, 0) INTO v_old FROM QNM_APAC_HULL_HOLD WHERE HOLD_NO = p_key FOR UPDATE;
    UPDATE QNM_APAC_HULL_HOLD
       SET GROSS_AMOUNT = ROUND(v_old * (1 + p_pct / 100), 2)
     WHERE HOLD_NO = p_key;
  EXCEPTION
    WHEN NO_DATA_FOUND THEN
      NULL;
  END adjust_0;

  PROCEDURE adjust_1(p_key IN VARCHAR2, p_pct IN NUMBER) IS
    v_old NUMBER;
  BEGIN
    SELECT NVL(GROSS_AMOUNT, 0) INTO v_old FROM QNM_APAC_HULL_HOLD WHERE HOLD_NO = p_key FOR UPDATE;
    UPDATE QNM_APAC_HULL_HOLD
       SET GROSS_AMOUNT = ROUND(v_old * (1 + p_pct / 100), 2)
     WHERE HOLD_NO = p_key;
  EXCEPTION
    WHEN NO_DATA_FOUND THEN
      NULL;
  END adjust_1;

  PROCEDURE adjust_2(p_key IN VARCHAR2, p_pct IN NUMBER) IS
    v_old NUMBER;
  BEGIN
    SELECT NVL(GROSS_AMOUNT, 0) INTO v_old FROM QNM_APAC_HULL_HOLD WHERE HOLD_NO = p_key FOR UPDATE;
    UPDATE QNM_APAC_HULL_HOLD
       SET GROSS_AMOUNT = ROUND(v_old * (1 + p_pct / 100), 2)
     WHERE HOLD_NO = p_key;
  EXCEPTION
    WHEN NO_DATA_FOUND THEN
      NULL;
  END adjust_2;

  PROCEDURE adjust_3(p_key IN VARCHAR2, p_pct IN NUMBER) IS
    v_old NUMBER;
  BEGIN
    SELECT NVL(GROSS_AMOUNT, 0) INTO v_old FROM QNM_APAC_HULL_HOLD WHERE HOLD_NO = p_key FOR UPDATE;
    UPDATE QNM_APAC_HULL_HOLD
       SET GROSS_AMOUNT = ROUND(v_old * (1 + p_pct / 100), 2)
     WHERE HOLD_NO = p_key;
  EXCEPTION
    WHEN NO_DATA_FOUND THEN
      NULL;
  END adjust_3;

  PROCEDURE adjust_4(p_key IN VARCHAR2, p_pct IN NUMBER) IS
    v_old NUMBER;
  BEGIN
    SELECT NVL(GROSS_AMOUNT, 0) INTO v_old FROM QNM_APAC_HULL_HOLD WHERE HOLD_NO = p_key FOR UPDATE;
    UPDATE QNM_APAC_HULL_HOLD
       SET GROSS_AMOUNT = ROUND(v_old * (1 + p_pct / 100), 2)
     WHERE HOLD_NO = p_key;
  EXCEPTION
    WHEN NO_DATA_FOUND THEN
      NULL;
  END adjust_4;

  PROCEDURE adjust_5(p_key IN VARCHAR2, p_pct IN NUMBER) IS
    v_old NUMBER;
  BEGIN
    SELECT NVL(GROSS_AMOUNT, 0) INTO v_old FROM QNM_APAC_HULL_HOLD WHERE HOLD_NO = p_key FOR UPDATE;
    UPDATE QNM_APAC_HULL_HOLD
       SET GROSS_AMOUNT = ROUND(v_old * (1 + p_pct / 100), 2)
     WHERE HOLD_NO = p_key;
  EXCEPTION
    WHEN NO_DATA_FOUND THEN
      NULL;
  END adjust_5;

  PROCEDURE adjust_6(p_key IN VARCHAR2, p_pct IN NUMBER) IS
    v_old NUMBER;
  BEGIN
    SELECT NVL(GROSS_AMOUNT, 0) INTO v_old FROM QNM_APAC_HULL_HOLD WHERE HOLD_NO = p_key FOR UPDATE;
    UPDATE QNM_APAC_HULL_HOLD
       SET GROSS_AMOUNT = ROUND(v_old * (1 + p_pct / 100), 2)
     WHERE HOLD_NO = p_key;
  EXCEPTION
    WHEN NO_DATA_FOUND THEN
      NULL;
  END adjust_6;

  PROCEDURE adjust_7(p_key IN VARCHAR2, p_pct IN NUMBER) IS
    v_old NUMBER;
  BEGIN
    SELECT NVL(GROSS_AMOUNT, 0) INTO v_old FROM QNM_APAC_HULL_HOLD WHERE HOLD_NO = p_key FOR UPDATE;
    UPDATE QNM_APAC_HULL_HOLD
       SET GROSS_AMOUNT = ROUND(v_old * (1 + p_pct / 100), 2)
     WHERE HOLD_NO = p_key;
  EXCEPTION
    WHEN NO_DATA_FOUND THEN
      NULL;
  END adjust_7;

  PROCEDURE adjust_8(p_key IN VARCHAR2, p_pct IN NUMBER) IS
    v_old NUMBER;
  BEGIN
    SELECT NVL(GROSS_AMOUNT, 0) INTO v_old FROM QNM_APAC_HULL_HOLD WHERE HOLD_NO = p_key FOR UPDATE;
    UPDATE QNM_APAC_HULL_HOLD
       SET GROSS_AMOUNT = ROUND(v_old * (1 + p_pct / 100), 2)
     WHERE HOLD_NO = p_key;
  EXCEPTION
    WHEN NO_DATA_FOUND THEN
      NULL;
  END adjust_8;

  PROCEDURE adjust_9(p_key IN VARCHAR2, p_pct IN NUMBER) IS
    v_old NUMBER;
  BEGIN
    SELECT NVL(GROSS_AMOUNT, 0) INTO v_old FROM QNM_APAC_HULL_HOLD WHERE HOLD_NO = p_key FOR UPDATE;
    UPDATE QNM_APAC_HULL_HOLD
       SET GROSS_AMOUNT = ROUND(v_old * (1 + p_pct / 100), 2)
     WHERE HOLD_NO = p_key;
  EXCEPTION
    WHEN NO_DATA_FOUND THEN
      NULL;
  END adjust_9;
END qnm_apac_hull_hold_pkg;
/
