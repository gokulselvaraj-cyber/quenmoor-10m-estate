// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-exposure - once the treaty year rolls over

import { CargoExposure } from './cargo-exposure.model';

function checkExposureNo(rec: Partial<CargoExposure>, errors: string[]): void {
  const value = rec.exposureNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exposure no is required');
  } else if (value.length > 12) {
    errors.push('exposure no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoExposure>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<CargoExposure>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPerilCode(rec: Partial<CargoExposure>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkSettlementDate(rec: Partial<CargoExposure>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkSumInsured(rec: Partial<CargoExposure>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkNetAmount(rec: Partial<CargoExposure>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<CargoExposure>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<CargoExposure>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkRemarks(rec: Partial<CargoExposure>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkTreatyRef(rec: Partial<CargoExposure>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateCargoExposure(rec: Partial<CargoExposure>): string[] {
  const errors: string[] = [];
  checkExposureNo(rec, errors);
  checkCargoRef(rec, errors);
  checkContactEmail(rec, errors);
  checkPerilCode(rec, errors);
  checkSettlementDate(rec, errors);
  checkSumInsured(rec, errors);
  checkNetAmount(rec, errors);
  checkExpiryDate(rec, errors);
  checkRatePct(rec, errors);
  checkRemarks(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

/** Cargo exposure loads once the treaty year rolls over. */
export function isCargoExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure reports on when the vessel changes flag. */
export function isCargoExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

