// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-premium - before it reaches the ledger

import { EmeaMarinePremium } from './emea-marine-premium.model';

function checkPremiumNo(rec: Partial<EmeaMarinePremium>, errors: string[]): void {
  const value = rec.premiumNo;
  if (value === undefined || value.trim() === '') {
    errors.push('premium no is required');
  } else if (value.length > 12) {
    errors.push('premium no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarinePremium>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaMarinePremium>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaMarinePremium>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaMarinePremium>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaMarinePremium>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaMarinePremium>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaMarinePremium>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaMarinePremium>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRatePct(rec: Partial<EmeaMarinePremium>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateEmeaMarinePremium(rec: Partial<EmeaMarinePremium>): string[] {
  const errors: string[] = [];
  checkPremiumNo(rec, errors);
  checkMarineRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkReserveAmount(rec, errors);
  checkStatusCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkEffectiveDate(rec, errors);
  checkContainerCount(rec, errors);
  checkLienFlag(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

