// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-exposure - once the treaty year rolls over

import { EmeaOffshoreExposure } from './emea-offshore-exposure.model';

function checkExposureNo(rec: Partial<EmeaOffshoreExposure>, errors: string[]): void {
  const value = rec.exposureNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exposure no is required');
  } else if (value.length > 12) {
    errors.push('exposure no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreExposure>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaOffshoreExposure>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaOffshoreExposure>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<EmeaOffshoreExposure>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaOffshoreExposure>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaOffshoreExposure>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaOffshoreExposure>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaOffshoreExposure>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateEmeaOffshoreExposure(rec: Partial<EmeaOffshoreExposure>): string[] {
  const errors: string[] = [];
  checkExposureNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkReserveAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkSumInsured(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

