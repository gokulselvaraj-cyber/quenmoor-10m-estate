// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-retrocession - so finance can reconcile

import { HullRetrocession } from './hull-retrocession.model';

function checkRetrocessionNo(rec: Partial<HullRetrocession>, errors: string[]): void {
  const value = rec.retrocessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('retrocession no is required');
  } else if (value.length > 12) {
    errors.push('retrocession no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<HullRetrocession>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkCargoClass(rec: Partial<HullRetrocession>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkExpiryDate(rec: Partial<HullRetrocession>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkRemarks(rec: Partial<HullRetrocession>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkNetAmount(rec: Partial<HullRetrocession>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkRatePct(rec: Partial<HullRetrocession>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCountryCode(rec: Partial<HullRetrocession>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkGrossWeightKg(rec: Partial<HullRetrocession>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkPriority(rec: Partial<HullRetrocession>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkGrossAmount(rec: Partial<HullRetrocession>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<HullRetrocession>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateHullRetrocession(rec: Partial<HullRetrocession>): string[] {
  const errors: string[] = [];
  checkRetrocessionNo(rec, errors);
  checkHullRef(rec, errors);
  checkCargoClass(rec, errors);
  checkExpiryDate(rec, errors);
  checkRemarks(rec, errors);
  checkNetAmount(rec, errors);
  checkRatePct(rec, errors);
  checkCountryCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkPriority(rec, errors);
  checkGrossAmount(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

