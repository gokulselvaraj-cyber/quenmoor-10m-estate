// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-clause - for sanction screening

import { InlandClause } from './inland-clause.model';

function checkClauseNo(rec: Partial<InlandClause>, errors: string[]): void {
  const value = rec.clauseNo;
  if (value === undefined || value.trim() === '') {
    errors.push('clause no is required');
  } else if (value.length > 12) {
    errors.push('clause no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<InlandClause>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkExpiryDate(rec: Partial<InlandClause>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<InlandClause>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCancelledFlag(rec: Partial<InlandClause>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkTaxAmount(rec: Partial<InlandClause>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<InlandClause>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<InlandClause>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkVoyageRef(rec: Partial<InlandClause>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<InlandClause>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateInlandClause(rec: Partial<InlandClause>): string[] {
  const errors: string[] = [];
  checkClauseNo(rec, errors);
  checkInlandRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCancelledFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkVoyageRef(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

