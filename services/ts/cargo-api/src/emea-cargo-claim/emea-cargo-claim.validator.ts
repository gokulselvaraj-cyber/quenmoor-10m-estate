// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-claim - when the surveyor report arrives

import { EmeaCargoClaim } from './emea-cargo-claim.model';

function checkClaimNo(rec: Partial<EmeaCargoClaim>, errors: string[]): void {
  const value = rec.claimNo;
  if (value === undefined || value.trim() === '') {
    errors.push('claim no is required');
  } else if (value.length > 12) {
    errors.push('claim no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoClaim>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<EmeaCargoClaim>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaCargoClaim>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkContactEmail(rec: Partial<EmeaCargoClaim>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaCargoClaim>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaCargoClaim>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaCargoClaim>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaCargoClaim>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaCargoClaim>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkStatusCode(rec: Partial<EmeaCargoClaim>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkVesselName(rec: Partial<EmeaCargoClaim>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateEmeaCargoClaim(rec: Partial<EmeaCargoClaim>): string[] {
  const errors: string[] = [];
  checkClaimNo(rec, errors);
  checkCargoRef(rec, errors);
  checkRemarks(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkContactEmail(rec, errors);
  checkCargoClass(rec, errors);
  checkReserveAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkLineCount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

