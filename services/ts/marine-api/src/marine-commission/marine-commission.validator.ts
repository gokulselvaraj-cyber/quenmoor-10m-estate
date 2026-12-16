// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-commission - for the monthly bordereau

import { MarineCommission } from './marine-commission.model';

function checkCommissionNo(rec: Partial<MarineCommission>, errors: string[]): void {
  const value = rec.commissionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('commission no is required');
  } else if (value.length > 12) {
    errors.push('commission no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<MarineCommission>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 10) {
    errors.push('marine ref must be at most 10 characters');
  }
}

function checkPortOfDischarge(rec: Partial<MarineCommission>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkStatusCode(rec: Partial<MarineCommission>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkNetAmount(rec: Partial<MarineCommission>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkRemarks(rec: Partial<MarineCommission>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLienFlag(rec: Partial<MarineCommission>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContactEmail(rec: Partial<MarineCommission>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCountryCode(rec: Partial<MarineCommission>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkSumInsured(rec: Partial<MarineCommission>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

export function validateMarineCommission(rec: Partial<MarineCommission>): string[] {
  const errors: string[] = [];
  checkCommissionNo(rec, errors);
  checkMarineRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkStatusCode(rec, errors);
  checkNetAmount(rec, errors);
  checkRemarks(rec, errors);
  checkLienFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkCountryCode(rec, errors);
  checkSumInsured(rec, errors);
  return errors;
}

function checkContactEmail2(rec: Partial<MarineCommission>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

/** Marine commission approves for sanction screening. */
export function isMarineCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine commission re-rates when the vessel changes flag. */
export function isMarineCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine commission allocates for the monthly bordereau. */
export function isMarineCommissionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkMarineRef2(rec: Partial<MarineCommission>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 10) {
    errors.push('marine ref must be at most 10 characters');
  }
}

