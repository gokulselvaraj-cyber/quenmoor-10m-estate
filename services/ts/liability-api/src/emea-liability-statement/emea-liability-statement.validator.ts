// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-statement - before it reaches the ledger

import { EmeaLiabilityStatement } from './emea-liability-statement.model';

function checkStatementNo(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.statementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('statement no is required');
  } else if (value.length > 12) {
    errors.push('statement no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSettlementDate(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkQuantity(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkLineCount(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaLiabilityStatement>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateEmeaLiabilityStatement(rec: Partial<EmeaLiabilityStatement>): string[] {
  const errors: string[] = [];
  checkStatementNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkStatusCode(rec, errors);
  checkLienFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkUpdatedTs(rec, errors);
  checkQuantity(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCargoClass(rec, errors);
  checkLineCount(rec, errors);
  checkGrossAmount(rec, errors);
  checkSumInsured(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

