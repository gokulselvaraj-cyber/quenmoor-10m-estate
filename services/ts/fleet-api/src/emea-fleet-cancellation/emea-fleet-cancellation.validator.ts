// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-cancellation - before it reaches the ledger

import { EmeaFleetCancellation } from './emea-fleet-cancellation.model';

function checkCancellationNo(rec: Partial<EmeaFleetCancellation>, errors: string[]): void {
  const value = rec.cancellationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cancellation no is required');
  } else if (value.length > 12) {
    errors.push('cancellation no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetCancellation>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaFleetCancellation>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaFleetCancellation>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaFleetCancellation>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaFleetCancellation>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaFleetCancellation>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaFleetCancellation>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<EmeaFleetCancellation>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

export function validateEmeaFleetCancellation(rec: Partial<EmeaFleetCancellation>): string[] {
  const errors: string[] = [];
  checkCancellationNo(rec, errors);
  checkFleetRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkGrossAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkExpiryDate(rec, errors);
  checkCountryCode(rec, errors);
  return errors;
}

