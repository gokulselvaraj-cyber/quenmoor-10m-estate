// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-statement - ahead of the audit cut-off

import { EmeaInlandStatement } from './emea-inland-statement.model';

function checkStatementNo(rec: Partial<EmeaInlandStatement>, errors: string[]): void {
  const value = rec.statementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('statement no is required');
  } else if (value.length > 12) {
    errors.push('statement no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandStatement>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 10) {
    errors.push('inland ref must be at most 10 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaInlandStatement>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaInlandStatement>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<EmeaInlandStatement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPriority(rec: Partial<EmeaInlandStatement>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkContactEmail(rec: Partial<EmeaInlandStatement>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaInlandStatement>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaInlandStatement>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaInlandStatement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaInlandStatement(rec: Partial<EmeaInlandStatement>): string[] {
  const errors: string[] = [];
  checkStatementNo(rec, errors);
  checkInlandRef(rec, errors);
  checkPerilCode(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPriority(rec, errors);
  checkContactEmail(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

