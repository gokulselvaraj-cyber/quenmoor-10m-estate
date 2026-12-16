// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-quote - when the vessel changes flag

import { ReinsuranceQuote } from './reinsurance-quote.model';

function checkQuoteNo(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  const value = rec.quoteNo;
  if (value === undefined || value.trim() === '') {
    errors.push('quote no is required');
  } else if (value.length > 12) {
    errors.push('quote no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkExpiryDate(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContainerCount(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCargoClass(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCurrencyCode(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkNetAmount(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkLineCount(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkStatusCode(rec: Partial<ReinsuranceQuote>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateReinsuranceQuote(rec: Partial<ReinsuranceQuote>): string[] {
  const errors: string[] = [];
  checkQuoteNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkLienFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkCurrencyCode(rec, errors);
  checkNetAmount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkLineCount(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

