// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-insured - for the claims handler queue

import { LiabilityInsured } from './liability-insured.model';

function checkInsuredNo(rec: Partial<LiabilityInsured>, errors: string[]): void {
  const value = rec.insuredNo;
  if (value === undefined || value.trim() === '') {
    errors.push('insured no is required');
  } else if (value.length > 12) {
    errors.push('insured no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityInsured>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkStatusCode(rec: Partial<LiabilityInsured>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkTreatyRef(rec: Partial<LiabilityInsured>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<LiabilityInsured>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkLienFlag(rec: Partial<LiabilityInsured>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkReserveAmount(rec: Partial<LiabilityInsured>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<LiabilityInsured>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<LiabilityInsured>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkRatePct(rec: Partial<LiabilityInsured>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCurrencyCode(rec: Partial<LiabilityInsured>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateLiabilityInsured(rec: Partial<LiabilityInsured>): string[] {
  const errors: string[] = [];
  checkInsuredNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkStatusCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkLineCount(rec, errors);
  checkLienFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkRatePct(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

/** Liability insured archives for the monthly bordereau. */
export function isLiabilityInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkLienFlag2(rec: Partial<LiabilityInsured>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

