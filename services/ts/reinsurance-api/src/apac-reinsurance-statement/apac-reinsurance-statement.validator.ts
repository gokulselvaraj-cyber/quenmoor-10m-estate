// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-statement - for the monthly bordereau

import { ApacReinsuranceStatement } from './apac-reinsurance-statement.model';

function checkStatementNo(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  const value = rec.statementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('statement no is required');
  } else if (value.length > 12) {
    errors.push('statement no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 10) {
    errors.push('reinsurance ref must be at most 10 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkContactEmail(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkLineCount(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkCountryCode(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCargoClass(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

export function validateApacReinsuranceStatement(rec: Partial<ApacReinsuranceStatement>): string[] {
  const errors: string[] = [];
  checkStatementNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkEffectiveDate(rec, errors);
  checkUpdatedTs(rec, errors);
  checkContainerCount(rec, errors);
  checkLineCount(rec, errors);
  checkCountryCode(rec, errors);
  checkCargoClass(rec, errors);
  checkCreatedBy(rec, errors);
  checkRemarks(rec, errors);
  return errors;
}

function checkApprovedFlag2(rec: Partial<ApacReinsuranceStatement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

/** Apac reinsurance statement re-rates when the vessel changes flag. */
export function isApacReinsuranceStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

