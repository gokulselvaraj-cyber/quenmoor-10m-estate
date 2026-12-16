// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-condition - once the treaty year rolls over

import { ApacOffshoreCondition } from './apac-offshore-condition.model';

function checkConditionNo(rec: Partial<ApacOffshoreCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreCondition>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<ApacOffshoreCondition>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkNetAmount(rec: Partial<ApacOffshoreCondition>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkLineCount(rec: Partial<ApacOffshoreCondition>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkTaxAmount(rec: Partial<ApacOffshoreCondition>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacOffshoreCondition>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacOffshoreCondition>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkTreatyRef(rec: Partial<ApacOffshoreCondition>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacOffshoreCondition>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateApacOffshoreCondition(rec: Partial<ApacOffshoreCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkSumInsured(rec, errors);
  checkNetAmount(rec, errors);
  checkLineCount(rec, errors);
  checkTaxAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCancelledFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

