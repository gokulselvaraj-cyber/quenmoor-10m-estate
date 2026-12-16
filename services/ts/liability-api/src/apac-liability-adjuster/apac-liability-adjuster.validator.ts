// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-adjuster - once the treaty year rolls over

import { ApacLiabilityAdjuster } from './apac-liability-adjuster.model';

function checkAdjusterNo(rec: Partial<ApacLiabilityAdjuster>, errors: string[]): void {
  const value = rec.adjusterNo;
  if (value === undefined || value.trim() === '') {
    errors.push('adjuster no is required');
  } else if (value.length > 12) {
    errors.push('adjuster no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityAdjuster>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacLiabilityAdjuster>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRemarks(rec: Partial<ApacLiabilityAdjuster>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLienFlag(rec: Partial<ApacLiabilityAdjuster>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkExpiryDate(rec: Partial<ApacLiabilityAdjuster>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkQuantity(rec: Partial<ApacLiabilityAdjuster>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkRatePct(rec: Partial<ApacLiabilityAdjuster>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacLiabilityAdjuster>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCargoClass(rec: Partial<ApacLiabilityAdjuster>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacLiabilityAdjuster>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateApacLiabilityAdjuster(rec: Partial<ApacLiabilityAdjuster>): string[] {
  const errors: string[] = [];
  checkAdjusterNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkRemarks(rec, errors);
  checkLienFlag(rec, errors);
  checkExpiryDate(rec, errors);
  checkQuantity(rec, errors);
  checkRatePct(rec, errors);
  checkTreatyRef(rec, errors);
  checkCargoClass(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

