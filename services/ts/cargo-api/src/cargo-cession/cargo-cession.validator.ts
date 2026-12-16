// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-cession - so finance can reconcile

import { CargoCession } from './cargo-cession.model';

function checkCessionNo(rec: Partial<CargoCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoCession>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<CargoCession>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkCountryCode(rec: Partial<CargoCession>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkTreatyRef(rec: Partial<CargoCession>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<CargoCession>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkNetAmount(rec: Partial<CargoCession>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkRatePct(rec: Partial<CargoCession>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkGrossAmount(rec: Partial<CargoCession>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkRemarks(rec: Partial<CargoCession>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkEffectiveDate(rec: Partial<CargoCession>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<CargoCession>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateCargoCession(rec: Partial<CargoCession>): string[] {
  const errors: string[] = [];
  checkCessionNo(rec, errors);
  checkCargoRef(rec, errors);
  checkPriority(rec, errors);
  checkCountryCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkQuantity(rec, errors);
  checkNetAmount(rec, errors);
  checkRatePct(rec, errors);
  checkGrossAmount(rec, errors);
  checkRemarks(rec, errors);
  checkEffectiveDate(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

