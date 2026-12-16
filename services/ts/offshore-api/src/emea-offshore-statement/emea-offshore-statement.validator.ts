// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-statement - for the quarter-end accrual

import { EmeaOffshoreStatement } from './emea-offshore-statement.model';

function checkStatementNo(rec: Partial<EmeaOffshoreStatement>, errors: string[]): void {
  const value = rec.statementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('statement no is required');
  } else if (value.length > 12) {
    errors.push('statement no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreStatement>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaOffshoreStatement>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaOffshoreStatement>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaOffshoreStatement>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaOffshoreStatement>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaOffshoreStatement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<EmeaOffshoreStatement>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaOffshoreStatement>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaOffshoreStatement>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaOffshoreStatement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaOffshoreStatement(rec: Partial<EmeaOffshoreStatement>): string[] {
  const errors: string[] = [];
  checkStatementNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkGrossAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkVoyageRef(rec, errors);
  checkContactEmail(rec, errors);
  checkSumInsured(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

