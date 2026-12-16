// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-policy - before it reaches the ledger

import { EmeaInlandPolicy } from './emea-inland-policy.model';

function checkPolicyNo(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  const value = rec.policyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('policy no is required');
  } else if (value.length > 12) {
    errors.push('policy no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLienFlag(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkRatePct(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaInlandPolicy>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateEmeaInlandPolicy(rec: Partial<EmeaInlandPolicy>): string[] {
  const errors: string[] = [];
  checkPolicyNo(rec, errors);
  checkInlandRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkVesselName(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLienFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkRatePct(rec, errors);
  checkCountryCode(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

