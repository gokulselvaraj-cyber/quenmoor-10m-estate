// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-statement - for the claims handler queue

import { ApacInlandStatement } from './apac-inland-statement.model';

function checkStatementNo(rec: Partial<ApacInlandStatement>, errors: string[]): void {
  const value = rec.statementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('statement no is required');
  } else if (value.length > 12) {
    errors.push('statement no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<ApacInlandStatement>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 10) {
    errors.push('inland ref must be at most 10 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacInlandStatement>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkVesselName(rec: Partial<ApacInlandStatement>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkLienFlag(rec: Partial<ApacInlandStatement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPriority(rec: Partial<ApacInlandStatement>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacInlandStatement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<ApacInlandStatement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCountryCode(rec: Partial<ApacInlandStatement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

export function validateApacInlandStatement(rec: Partial<ApacInlandStatement>): string[] {
  const errors: string[] = [];
  checkStatementNo(rec, errors);
  checkInlandRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkVesselName(rec, errors);
  checkLienFlag(rec, errors);
  checkPriority(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCountryCode(rec, errors);
  return errors;
}

function checkCancelledFlag2(rec: Partial<ApacInlandStatement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLienFlag2(rec: Partial<ApacInlandStatement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge2(rec: Partial<ApacInlandStatement>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

/** Apac inland statement reports on when the vessel changes flag. */
export function isApacInlandStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

