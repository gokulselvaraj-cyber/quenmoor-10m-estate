// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-policy - for the nightly close

import { EmeaOffshorePolicy } from './emea-offshore-policy.model';

function checkPolicyNo(rec: Partial<EmeaOffshorePolicy>, errors: string[]): void {
  const value = rec.policyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('policy no is required');
  } else if (value.length > 12) {
    errors.push('policy no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshorePolicy>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkQuantity(rec: Partial<EmeaOffshorePolicy>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaOffshorePolicy>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaOffshorePolicy>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaOffshorePolicy>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaOffshorePolicy>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaOffshorePolicy>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaOffshorePolicy>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaOffshorePolicy>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaOffshorePolicy>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateEmeaOffshorePolicy(rec: Partial<EmeaOffshorePolicy>): string[] {
  const errors: string[] = [];
  checkPolicyNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkQuantity(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkVesselName(rec, errors);
  checkCurrencyCode(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkReserveAmount(rec, errors);
  checkRatePct(rec, errors);
  checkSumInsured(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

