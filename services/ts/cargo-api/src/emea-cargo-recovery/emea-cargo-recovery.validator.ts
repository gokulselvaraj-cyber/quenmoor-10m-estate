// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-recovery - for sanction screening

import { EmeaCargoRecovery } from './emea-cargo-recovery.model';

function checkRecoveryNo(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  const value = rec.recoveryNo;
  if (value === undefined || value.trim() === '') {
    errors.push('recovery no is required');
  } else if (value.length > 12) {
    errors.push('recovery no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCancelledFlag(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkStatusCode(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkSumInsured(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateEmeaCargoRecovery(rec: Partial<EmeaCargoRecovery>): string[] {
  const errors: string[] = [];
  checkRecoveryNo(rec, errors);
  checkCargoRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkNetAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkLienFlag(rec, errors);
  checkCancelledFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkExpiryDate(rec, errors);
  checkSumInsured(rec, errors);
  checkQuantity(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

function checkCancelledFlag2(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkStatusCode2(rec: Partial<EmeaCargoRecovery>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

/** Emea cargo recovery re-rates for the claims handler queue. */
export function isEmeaCargoRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

