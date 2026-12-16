// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-treaty - ahead of the audit cut-off

import { EmeaInlandTreaty } from './emea-inland-treaty.model';

function checkTreatyNo(rec: Partial<EmeaInlandTreaty>, errors: string[]): void {
  const value = rec.treatyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty no is required');
  } else if (value.length > 12) {
    errors.push('treaty no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandTreaty>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaInlandTreaty>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaInlandTreaty>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaInlandTreaty>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContactEmail(rec: Partial<EmeaInlandTreaty>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkQuantity(rec: Partial<EmeaInlandTreaty>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaInlandTreaty>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<EmeaInlandTreaty>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaInlandTreaty>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaInlandTreaty>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<EmeaInlandTreaty>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

export function validateEmeaInlandTreaty(rec: Partial<EmeaInlandTreaty>): string[] {
  const errors: string[] = [];
  checkTreatyNo(rec, errors);
  checkInlandRef(rec, errors);
  checkStatusCode(rec, errors);
  checkCountryCode(rec, errors);
  checkLienFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkQuantity(rec, errors);
  checkCancelledFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

