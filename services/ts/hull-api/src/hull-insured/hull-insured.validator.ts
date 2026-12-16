// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-insured - before it reaches the ledger

import { HullInsured } from './hull-insured.model';

function checkInsuredNo(rec: Partial<HullInsured>, errors: string[]): void {
  const value = rec.insuredNo;
  if (value === undefined || value.trim() === '') {
    errors.push('insured no is required');
  } else if (value.length > 12) {
    errors.push('insured no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<HullInsured>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<HullInsured>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkRemarks(rec: Partial<HullInsured>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkContainerCount(rec: Partial<HullInsured>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkQuantity(rec: Partial<HullInsured>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkExpiryDate(rec: Partial<HullInsured>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<HullInsured>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCargoClass(rec: Partial<HullInsured>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkLienFlag(rec: Partial<HullInsured>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateHullInsured(rec: Partial<HullInsured>): string[] {
  const errors: string[] = [];
  checkInsuredNo(rec, errors);
  checkHullRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkRemarks(rec, errors);
  checkContainerCount(rec, errors);
  checkQuantity(rec, errors);
  checkExpiryDate(rec, errors);
  checkRatePct(rec, errors);
  checkCargoClass(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

