// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-excess - ahead of the audit cut-off

import { EmeaInlandExcess } from './emea-inland-excess.model';

function checkExcessNo(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.excessNo;
  if (value === undefined || value.trim() === '') {
    errors.push('excess no is required');
  } else if (value.length > 12) {
    errors.push('excess no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkLineCount(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaInlandExcess>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateEmeaInlandExcess(rec: Partial<EmeaInlandExcess>): string[] {
  const errors: string[] = [];
  checkExcessNo(rec, errors);
  checkInlandRef(rec, errors);
  checkContainerCount(rec, errors);
  checkCreatedBy(rec, errors);
  checkInsuredName(rec, errors);
  checkCountryCode(rec, errors);
  checkCreatedTs(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkExpiryDate(rec, errors);
  checkLineCount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkContactEmail(rec, errors);
  checkCargoClass(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

