// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-currency - before it reaches the ledger

import { ApacMarineCurrency } from './apac-marine-currency.model';

function checkCurrencyNo(rec: Partial<ApacMarineCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineCurrency>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacMarineCurrency>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacMarineCurrency>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacMarineCurrency>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkSumInsured(rec: Partial<ApacMarineCurrency>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ApacMarineCurrency>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkReserveAmount(rec: Partial<ApacMarineCurrency>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<ApacMarineCurrency>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<ApacMarineCurrency>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCreatedBy(rec: Partial<ApacMarineCurrency>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<ApacMarineCurrency>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateApacMarineCurrency(rec: Partial<ApacMarineCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkMarineRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkSumInsured(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkReserveAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

