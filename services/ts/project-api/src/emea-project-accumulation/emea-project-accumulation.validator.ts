// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-accumulation - after the broker amends the slip

import { EmeaProjectAccumulation } from './emea-project-accumulation.model';

function checkAccumulationNo(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.accumulationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('accumulation no is required');
  } else if (value.length > 12) {
    errors.push('accumulation no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 10) {
    errors.push('project ref must be at most 10 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCargoClass(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateEmeaProjectAccumulation(rec: Partial<EmeaProjectAccumulation>): string[] {
  const errors: string[] = [];
  checkAccumulationNo(rec, errors);
  checkProjectRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkContainerCount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkGrossAmount(rec, errors);
  checkCargoClass(rec, errors);
  checkReserveAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkBrokerRef(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

function checkBrokerRef2(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkGrossAmount2(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkReserveAmount2(rec: Partial<EmeaProjectAccumulation>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

