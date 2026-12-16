// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-claim - for the quarter-end accrual

import { ReinsuranceClaim } from './reinsurance-claim.model';

function checkClaimNo(rec: Partial<ReinsuranceClaim>, errors: string[]): void {
  const value = rec.claimNo;
  if (value === undefined || value.trim() === '') {
    errors.push('claim no is required');
  } else if (value.length > 12) {
    errors.push('claim no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceClaim>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<ReinsuranceClaim>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<ReinsuranceClaim>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkSettlementDate(rec: Partial<ReinsuranceClaim>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<ReinsuranceClaim>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkLienFlag(rec: Partial<ReinsuranceClaim>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkGrossAmount(rec: Partial<ReinsuranceClaim>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ReinsuranceClaim>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateReinsuranceClaim(rec: Partial<ReinsuranceClaim>): string[] {
  const errors: string[] = [];
  checkClaimNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkCargoClass(rec, errors);
  checkSettlementDate(rec, errors);
  checkTaxAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

