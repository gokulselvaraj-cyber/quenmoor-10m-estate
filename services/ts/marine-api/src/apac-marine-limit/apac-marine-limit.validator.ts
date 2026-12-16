// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-limit - once the treaty year rolls over

import { ApacMarineLimit } from './apac-marine-limit.model';

function checkLimitNo(rec: Partial<ApacMarineLimit>, errors: string[]): void {
  const value = rec.limitNo;
  if (value === undefined || value.trim() === '') {
    errors.push('limit no is required');
  } else if (value.length > 12) {
    errors.push('limit no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineLimit>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacMarineLimit>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<ApacMarineLimit>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<ApacMarineLimit>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacMarineLimit>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<ApacMarineLimit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<ApacMarineLimit>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacMarineLimit>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPriority(rec: Partial<ApacMarineLimit>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

export function validateApacMarineLimit(rec: Partial<ApacMarineLimit>): string[] {
  const errors: string[] = [];
  checkLimitNo(rec, errors);
  checkMarineRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkTaxAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkCreatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

