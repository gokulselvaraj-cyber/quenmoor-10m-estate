// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-bordereau - before it reaches the ledger

import { CargoBordereau } from './cargo-bordereau.model';

function checkBordereauNo(rec: Partial<CargoBordereau>, errors: string[]): void {
  const value = rec.bordereauNo;
  if (value === undefined || value.trim() === '') {
    errors.push('bordereau no is required');
  } else if (value.length > 12) {
    errors.push('bordereau no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoBordereau>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

function checkDeductibleAmount(rec: Partial<CargoBordereau>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkStatusCode(rec: Partial<CargoBordereau>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCreatedBy(rec: Partial<CargoBordereau>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<CargoBordereau>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<CargoBordereau>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<CargoBordereau>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkInsuredName(rec: Partial<CargoBordereau>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkGrossWeightKg(rec: Partial<CargoBordereau>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateCargoBordereau(rec: Partial<CargoBordereau>): string[] {
  const errors: string[] = [];
  checkBordereauNo(rec, errors);
  checkCargoRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkStatusCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkCancelledFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkInsuredName(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

function checkCreatedBy2(rec: Partial<CargoBordereau>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCargoRef2(rec: Partial<CargoBordereau>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

