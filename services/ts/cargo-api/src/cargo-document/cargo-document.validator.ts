// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-document - before it reaches the ledger

import { CargoDocument } from './cargo-document.model';

function checkDocumentNo(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.documentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('document no is required');
  } else if (value.length > 12) {
    errors.push('document no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCreatedBy(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkContactEmail(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkNetAmount(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkLineCount(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkReserveAmount(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkGrossAmount(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<CargoDocument>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateCargoDocument(rec: Partial<CargoDocument>): string[] {
  const errors: string[] = [];
  checkDocumentNo(rec, errors);
  checkCargoRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkCurrencyCode(rec, errors);
  checkContactEmail(rec, errors);
  checkNetAmount(rec, errors);
  checkLineCount(rec, errors);
  checkReserveAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkInsuredName(rec, errors);
  checkGrossAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

