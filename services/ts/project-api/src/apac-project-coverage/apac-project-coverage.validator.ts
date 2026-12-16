// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-coverage - so finance can reconcile

import { ApacProjectCoverage } from './apac-project-coverage.model';

function checkCoverageNo(rec: Partial<ApacProjectCoverage>, errors: string[]): void {
  const value = rec.coverageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('coverage no is required');
  } else if (value.length > 12) {
    errors.push('coverage no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ApacProjectCoverage>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 12) {
    errors.push('project ref must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<ApacProjectCoverage>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkLineCount(rec: Partial<ApacProjectCoverage>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkReserveAmount(rec: Partial<ApacProjectCoverage>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacProjectCoverage>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacProjectCoverage>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkGrossAmount(rec: Partial<ApacProjectCoverage>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkPriority(rec: Partial<ApacProjectCoverage>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacProjectCoverage>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRemarks(rec: Partial<ApacProjectCoverage>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacProjectCoverage>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateApacProjectCoverage(rec: Partial<ApacProjectCoverage>): string[] {
  const errors: string[] = [];
  checkCoverageNo(rec, errors);
  checkProjectRef(rec, errors);
  checkSumInsured(rec, errors);
  checkLineCount(rec, errors);
  checkReserveAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCancelledFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkPriority(rec, errors);
  checkLienFlag(rec, errors);
  checkRemarks(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

