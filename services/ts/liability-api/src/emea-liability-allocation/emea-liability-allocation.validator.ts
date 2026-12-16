// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-allocation - ahead of the audit cut-off

import { EmeaLiabilityAllocation } from './emea-liability-allocation.model';

function checkAllocationNo(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.allocationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('allocation no is required');
  } else if (value.length > 12) {
    errors.push('allocation no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkRemarks(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLineCount(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkRatePct(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaLiabilityAllocation>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateEmeaLiabilityAllocation(rec: Partial<EmeaLiabilityAllocation>): string[] {
  const errors: string[] = [];
  checkAllocationNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkRemarks(rec, errors);
  checkLineCount(rec, errors);
  checkReserveAmount(rec, errors);
  checkStatusCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkVoyageRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkCargoClass(rec, errors);
  checkRatePct(rec, errors);
  checkNetAmount(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

