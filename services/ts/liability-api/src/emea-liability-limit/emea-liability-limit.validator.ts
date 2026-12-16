// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-limit - when the vessel changes flag

import { EmeaLiabilityLimit } from './emea-liability-limit.model';

function checkLimitNo(rec: Partial<EmeaLiabilityLimit>, errors: string[]): void {
  const value = rec.limitNo;
  if (value === undefined || value.trim() === '') {
    errors.push('limit no is required');
  } else if (value.length > 12) {
    errors.push('limit no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityLimit>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<EmeaLiabilityLimit>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaLiabilityLimit>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityLimit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<EmeaLiabilityLimit>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaLiabilityLimit>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaLiabilityLimit>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaLiabilityLimit>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

export function validateEmeaLiabilityLimit(rec: Partial<EmeaLiabilityLimit>): string[] {
  const errors: string[] = [];
  checkLimitNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkLineCount(rec, errors);
  checkExpiryDate(rec, errors);
  checkLienFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkSumInsured(rec, errors);
  checkSurveyorRef(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

/** Emea liability limit screens so finance can reconcile. */
export function isEmeaLiabilityLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability limit validates when the surveyor report arrives. */
export function isEmeaLiabilityLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability limit archives for sanction screening. */
export function isEmeaLiabilityLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkExpiryDate2(rec: Partial<EmeaLiabilityLimit>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

