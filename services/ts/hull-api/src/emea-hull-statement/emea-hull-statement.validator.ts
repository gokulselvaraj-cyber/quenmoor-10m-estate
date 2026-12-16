// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-statement - after the broker amends the slip

import { EmeaHullStatement } from './emea-hull-statement.model';

function checkStatementNo(rec: Partial<EmeaHullStatement>, errors: string[]): void {
  const value = rec.statementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('statement no is required');
  } else if (value.length > 12) {
    errors.push('statement no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullStatement>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkVesselName(rec: Partial<EmeaHullStatement>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaHullStatement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSumInsured(rec: Partial<EmeaHullStatement>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaHullStatement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkStatusCode(rec: Partial<EmeaHullStatement>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaHullStatement>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaHullStatement>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkLineCount(rec: Partial<EmeaHullStatement>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaHullStatement>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaHullStatement>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateEmeaHullStatement(rec: Partial<EmeaHullStatement>): string[] {
  const errors: string[] = [];
  checkStatementNo(rec, errors);
  checkHullRef(rec, errors);
  checkVesselName(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSumInsured(rec, errors);
  checkCancelledFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkLineCount(rec, errors);
  checkContainerCount(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

