// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-bordereau - before it reaches the ledger

import { EmeaProjectBordereau } from './emea-project-bordereau.model';

function checkBordereauNo(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  const value = rec.bordereauNo;
  if (value === undefined || value.trim() === '') {
    errors.push('bordereau no is required');
  } else if (value.length > 12) {
    errors.push('bordereau no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 16) {
    errors.push('project ref must be at most 16 characters');
  }
}

function checkLineCount(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaProjectBordereau(rec: Partial<EmeaProjectBordereau>): string[] {
  const errors: string[] = [];
  checkBordereauNo(rec, errors);
  checkProjectRef(rec, errors);
  checkLineCount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkTaxAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

function checkProjectRef2(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 16) {
    errors.push('project ref must be at most 16 characters');
  }
}

function checkEffectiveDate2(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkApprovedFlag2(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkDeductibleAmount2(rec: Partial<EmeaProjectBordereau>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

