// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-deductible - for the monthly bordereau

import { BrokerDeductible } from './broker-deductible.model';

function checkDeductibleNo(rec: Partial<BrokerDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerDeductible>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<BrokerDeductible>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<BrokerDeductible>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCurrencyCode(rec: Partial<BrokerDeductible>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkTreatyRef(rec: Partial<BrokerDeductible>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<BrokerDeductible>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkContactEmail(rec: Partial<BrokerDeductible>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkTaxAmount(rec: Partial<BrokerDeductible>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

export function validateBrokerDeductible(rec: Partial<BrokerDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCurrencyCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkLineCount(rec, errors);
  checkContactEmail(rec, errors);
  checkTaxAmount(rec, errors);
  return errors;
}

function checkContactEmail2(rec: Partial<BrokerDeductible>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCurrencyCode2(rec: Partial<BrokerDeductible>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

/** Broker deductible recalculates after the broker amends the slip. */
export function isBrokerDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkCancelledFlag2(rec: Partial<BrokerDeductible>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkSettlementDate2(rec: Partial<BrokerDeductible>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

