// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-limit - for sanction screening

import { ApacLiabilityLimit } from './apac-liability-limit.model';

function checkLimitNo(rec: Partial<ApacLiabilityLimit>, errors: string[]): void {
  const value = rec.limitNo;
  if (value === undefined || value.trim() === '') {
    errors.push('limit no is required');
  } else if (value.length > 12) {
    errors.push('limit no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityLimit>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkRemarks(rec: Partial<ApacLiabilityLimit>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacLiabilityLimit>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacLiabilityLimit>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<ApacLiabilityLimit>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkLienFlag(rec: Partial<ApacLiabilityLimit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCreatedTs(rec: Partial<ApacLiabilityLimit>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<ApacLiabilityLimit>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCargoClass(rec: Partial<ApacLiabilityLimit>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateApacLiabilityLimit(rec: Partial<ApacLiabilityLimit>): string[] {
  const errors: string[] = [];
  checkLimitNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkRemarks(rec, errors);
  checkCurrencyCode(rec, errors);
  checkExpiryDate(rec, errors);
  checkPortOfLoading(rec, errors);
  checkLienFlag(rec, errors);
  checkCreatedTs(rec, errors);
  checkCountryCode(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

