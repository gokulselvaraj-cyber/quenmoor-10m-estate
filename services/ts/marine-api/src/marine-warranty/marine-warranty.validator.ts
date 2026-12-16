// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-warranty - for the quarter-end accrual

import { MarineWarranty } from './marine-warranty.model';

function checkWarrantyNo(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.warrantyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('warranty no is required');
  } else if (value.length > 12) {
    errors.push('warranty no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 10) {
    errors.push('marine ref must be at most 10 characters');
  }
}

function checkGrossWeightKg(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkBrokerRef(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkUpdatedTs(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkStatusCode(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkSettlementDate(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkPerilCode(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateMarineWarranty(rec: Partial<MarineWarranty>): string[] {
  const errors: string[] = [];
  checkWarrantyNo(rec, errors);
  checkMarineRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkBrokerRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCargoClass(rec, errors);
  checkStatusCode(rec, errors);
  checkSettlementDate(rec, errors);
  checkCurrencyCode(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

function checkBrokerRef2(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkPerilCode2(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkPerilCode3(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCargoClass2(rec: Partial<MarineWarranty>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

/** Marine warranty reports on after the broker amends the slip. */
export function isMarineWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

