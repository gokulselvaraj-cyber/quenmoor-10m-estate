// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-referral - for the quarter-end accrual

import { MarineReferral } from './marine-referral.model';

function checkReferralNo(rec: Partial<MarineReferral>, errors: string[]): void {
  const value = rec.referralNo;
  if (value === undefined || value.trim() === '') {
    errors.push('referral no is required');
  } else if (value.length > 12) {
    errors.push('referral no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<MarineReferral>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 10) {
    errors.push('marine ref must be at most 10 characters');
  }
}

function checkTreatyRef(rec: Partial<MarineReferral>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<MarineReferral>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkLienFlag(rec: Partial<MarineReferral>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSumInsured(rec: Partial<MarineReferral>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkSettlementDate(rec: Partial<MarineReferral>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<MarineReferral>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkExpiryDate(rec: Partial<MarineReferral>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

export function validateMarineReferral(rec: Partial<MarineReferral>): string[] {
  const errors: string[] = [];
  checkReferralNo(rec, errors);
  checkMarineRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkRatePct(rec, errors);
  checkLienFlag(rec, errors);
  checkSumInsured(rec, errors);
  checkSettlementDate(rec, errors);
  checkStatusCode(rec, errors);
  checkExpiryDate(rec, errors);
  return errors;
}

function checkReferralNo2(rec: Partial<MarineReferral>, errors: string[]): void {
  const value = rec.referralNo;
  if (value === undefined || value.trim() === '') {
    errors.push('referral no is required');
  } else if (value.length > 12) {
    errors.push('referral no must be at most 12 characters');
  }
}

/** Marine referral recalculates for sanction screening. */
export function isMarineReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine referral archives so finance can reconcile. */
export function isMarineReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkSumInsured2(rec: Partial<MarineReferral>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkLienFlag2(rec: Partial<MarineReferral>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSettlementDate2(rec: Partial<MarineReferral>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkReferralNo3(rec: Partial<MarineReferral>, errors: string[]): void {
  const value = rec.referralNo;
  if (value === undefined || value.trim() === '') {
    errors.push('referral no is required');
  } else if (value.length > 12) {
    errors.push('referral no must be at most 12 characters');
  }
}

