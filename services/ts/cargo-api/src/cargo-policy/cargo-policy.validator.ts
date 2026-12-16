// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-policy - when the vessel changes flag

import { CargoPolicy } from './cargo-policy.model';

function checkPolicyNo(rec: Partial<CargoPolicy>, errors: string[]): void {
  const value = rec.policyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('policy no is required');
  } else if (value.length > 12) {
    errors.push('policy no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoPolicy>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<CargoPolicy>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<CargoPolicy>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkGrossAmount(rec: Partial<CargoPolicy>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<CargoPolicy>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<CargoPolicy>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCancelledFlag(rec: Partial<CargoPolicy>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCurrencyCode(rec: Partial<CargoPolicy>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkLienFlag(rec: Partial<CargoPolicy>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateCargoPolicy(rec: Partial<CargoPolicy>): string[] {
  const errors: string[] = [];
  checkPolicyNo(rec, errors);
  checkCargoRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkPortOfLoading(rec, errors);
  checkGrossAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCurrencyCode(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

