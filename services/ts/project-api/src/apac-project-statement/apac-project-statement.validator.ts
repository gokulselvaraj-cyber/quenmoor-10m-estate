// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-statement - for the monthly bordereau

import { ApacProjectStatement } from './apac-project-statement.model';

function checkStatementNo(rec: Partial<ApacProjectStatement>, errors: string[]): void {
  const value = rec.statementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('statement no is required');
  } else if (value.length > 12) {
    errors.push('statement no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ApacProjectStatement>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 12) {
    errors.push('project ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacProjectStatement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCountryCode(rec: Partial<ApacProjectStatement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkStatusCode(rec: Partial<ApacProjectStatement>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkPriority(rec: Partial<ApacProjectStatement>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkNetAmount(rec: Partial<ApacProjectStatement>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<ApacProjectStatement>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkRemarks(rec: Partial<ApacProjectStatement>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

export function validateApacProjectStatement(rec: Partial<ApacProjectStatement>): string[] {
  const errors: string[] = [];
  checkStatementNo(rec, errors);
  checkProjectRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCountryCode(rec, errors);
  checkStatusCode(rec, errors);
  checkPriority(rec, errors);
  checkNetAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkRemarks(rec, errors);
  return errors;
}

function checkStatementNo2(rec: Partial<ApacProjectStatement>, errors: string[]): void {
  const value = rec.statementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('statement no is required');
  } else if (value.length > 12) {
    errors.push('statement no must be at most 12 characters');
  }
}

function checkApprovedFlag2(rec: Partial<ApacProjectStatement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkProjectRef2(rec: Partial<ApacProjectStatement>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 12) {
    errors.push('project ref must be at most 12 characters');
  }
}

