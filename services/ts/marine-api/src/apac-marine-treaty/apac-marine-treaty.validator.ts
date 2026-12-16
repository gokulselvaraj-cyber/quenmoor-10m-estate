// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-treaty - for the monthly bordereau

import { ApacMarineTreaty } from './apac-marine-treaty.model';

function checkTreatyNo(rec: Partial<ApacMarineTreaty>, errors: string[]): void {
  const value = rec.treatyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty no is required');
  } else if (value.length > 12) {
    errors.push('treaty no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineTreaty>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkCountryCode(rec: Partial<ApacMarineTreaty>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkPerilCode(rec: Partial<ApacMarineTreaty>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacMarineTreaty>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkStatusCode(rec: Partial<ApacMarineTreaty>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacMarineTreaty>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkRemarks(rec: Partial<ApacMarineTreaty>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLienFlag(rec: Partial<ApacMarineTreaty>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateApacMarineTreaty(rec: Partial<ApacMarineTreaty>): string[] {
  const errors: string[] = [];
  checkTreatyNo(rec, errors);
  checkMarineRef(rec, errors);
  checkCountryCode(rec, errors);
  checkPerilCode(rec, errors);
  checkCurrencyCode(rec, errors);
  checkStatusCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkRemarks(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

