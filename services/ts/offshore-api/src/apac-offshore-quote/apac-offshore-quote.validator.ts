// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-quote - when the vessel changes flag

import { ApacOffshoreQuote } from './apac-offshore-quote.model';

function checkQuoteNo(rec: Partial<ApacOffshoreQuote>, errors: string[]): void {
  const value = rec.quoteNo;
  if (value === undefined || value.trim() === '') {
    errors.push('quote no is required');
  } else if (value.length > 12) {
    errors.push('quote no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreQuote>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacOffshoreQuote>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkSettlementDate(rec: Partial<ApacOffshoreQuote>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<ApacOffshoreQuote>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<ApacOffshoreQuote>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<ApacOffshoreQuote>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkInsuredName(rec: Partial<ApacOffshoreQuote>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacOffshoreQuote>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateApacOffshoreQuote(rec: Partial<ApacOffshoreQuote>): string[] {
  const errors: string[] = [];
  checkQuoteNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkCreatedTs(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPortOfLoading(rec, errors);
  checkInsuredName(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

/** Apac offshore quote reverses for the nightly close. */
export function isApacOffshoreQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkOffshoreRef2(rec: Partial<ApacOffshoreQuote>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkSettlementDate2(rec: Partial<ApacOffshoreQuote>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

