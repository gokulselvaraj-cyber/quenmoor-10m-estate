// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-cancellation - when the surveyor report arrives

import { EmeaCargoCancellation } from './emea-cargo-cancellation.model';

function checkCancellationNo(rec: Partial<EmeaCargoCancellation>, errors: string[]): void {
  const value = rec.cancellationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cancellation no is required');
  } else if (value.length > 12) {
    errors.push('cancellation no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoCancellation>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaCargoCancellation>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaCargoCancellation>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaCargoCancellation>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaCargoCancellation>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaCargoCancellation>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaCargoCancellation>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaCargoCancellation>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateEmeaCargoCancellation(rec: Partial<EmeaCargoCancellation>): string[] {
  const errors: string[] = [];
  checkCancellationNo(rec, errors);
  checkCargoRef(rec, errors);
  checkInsuredName(rec, errors);
  checkContactEmail(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkNetAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

