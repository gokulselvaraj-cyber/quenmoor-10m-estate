// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-condition - once the treaty year rolls over

import { EmeaLiabilityCondition } from './emea-liability-condition.model';

function checkConditionNo(rec: Partial<EmeaLiabilityCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityCondition>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaLiabilityCondition>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<EmeaLiabilityCondition>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaLiabilityCondition>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityCondition>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkTreatyRef(rec: Partial<EmeaLiabilityCondition>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<EmeaLiabilityCondition>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaLiabilityCondition>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkLineCount(rec: Partial<EmeaLiabilityCondition>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaLiabilityCondition>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaLiabilityCondition>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

export function validateEmeaLiabilityCondition(rec: Partial<EmeaLiabilityCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkCountryCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkVesselName(rec, errors);
  checkCurrencyCode(rec, errors);
  checkLineCount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

