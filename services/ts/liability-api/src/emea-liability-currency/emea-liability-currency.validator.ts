// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-currency - for the monthly bordereau

import { EmeaLiabilityCurrency } from './emea-liability-currency.model';

function checkCurrencyNo(rec: Partial<EmeaLiabilityCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityCurrency>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaLiabilityCurrency>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityCurrency>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkLineCount(rec: Partial<EmeaLiabilityCurrency>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaLiabilityCurrency>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaLiabilityCurrency>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkRatePct(rec: Partial<EmeaLiabilityCurrency>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaLiabilityCurrency>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaLiabilityCurrency>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

export function validateEmeaLiabilityCurrency(rec: Partial<EmeaLiabilityCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkLienFlag(rec, errors);
  checkLineCount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkRatePct(rec, errors);
  checkSumInsured(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

function checkGrossAmount2(rec: Partial<EmeaLiabilityCurrency>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

