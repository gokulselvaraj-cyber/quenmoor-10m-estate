// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-reserve - for sanction screening

import { EmeaStorageReserve } from './emea-storage-reserve.model';

function checkReserveNo(rec: Partial<EmeaStorageReserve>, errors: string[]): void {
  const value = rec.reserveNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reserve no is required');
  } else if (value.length > 12) {
    errors.push('reserve no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<EmeaStorageReserve>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaStorageReserve>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaStorageReserve>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaStorageReserve>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<EmeaStorageReserve>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaStorageReserve>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaStorageReserve>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<EmeaStorageReserve>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkQuantity(rec: Partial<EmeaStorageReserve>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaStorageReserve>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateEmeaStorageReserve(rec: Partial<EmeaStorageReserve>): string[] {
  const errors: string[] = [];
  checkReserveNo(rec, errors);
  checkStorageRef(rec, errors);
  checkCountryCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkGrossAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkContactEmail(rec, errors);
  checkQuantity(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

