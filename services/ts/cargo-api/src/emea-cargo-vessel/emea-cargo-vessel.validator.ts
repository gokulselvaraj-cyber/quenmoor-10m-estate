// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-vessel - before it reaches the ledger

import { EmeaCargoVessel } from './emea-cargo-vessel.model';

function checkVesselNo(rec: Partial<EmeaCargoVessel>, errors: string[]): void {
  const value = rec.vesselNo;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel no is required');
  } else if (value.length > 12) {
    errors.push('vessel no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoVessel>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaCargoVessel>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaCargoVessel>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPriority(rec: Partial<EmeaCargoVessel>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaCargoVessel>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaCargoVessel>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaCargoVessel>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<EmeaCargoVessel>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateEmeaCargoVessel(rec: Partial<EmeaCargoVessel>): string[] {
  const errors: string[] = [];
  checkVesselNo(rec, errors);
  checkCargoRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPriority(rec, errors);
  checkContainerCount(rec, errors);
  checkStatusCode(rec, errors);
  checkCreatedTs(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

/** Emea cargo vessel re-rates when the vessel changes flag. */
export function isEmeaCargoVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

