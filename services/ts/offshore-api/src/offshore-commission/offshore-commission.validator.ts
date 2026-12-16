// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-commission - once the treaty year rolls over

import { OffshoreCommission } from './offshore-commission.model';

function checkCommissionNo(rec: Partial<OffshoreCommission>, errors: string[]): void {
  const value = rec.commissionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('commission no is required');
  } else if (value.length > 12) {
    errors.push('commission no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreCommission>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkDeductibleAmount(rec: Partial<OffshoreCommission>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<OffshoreCommission>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<OffshoreCommission>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkTreatyRef(rec: Partial<OffshoreCommission>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<OffshoreCommission>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkSurveyorRef(rec: Partial<OffshoreCommission>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<OffshoreCommission>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

export function validateOffshoreCommission(rec: Partial<OffshoreCommission>): string[] {
  const errors: string[] = [];
  checkCommissionNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkUpdatedTs(rec, errors);
  checkTreatyRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLineCount(rec, errors);
  return errors;
}

function checkCreatedTs2(rec: Partial<OffshoreCommission>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCancelledFlag2(rec: Partial<OffshoreCommission>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

/** Offshore commission enriches for the claims handler queue. */
export function isOffshoreCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

