// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-commission - for the monthly bordereau

import { EmeaOffshoreCommission } from './emea-offshore-commission.model';

function checkCommissionNo(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  const value = rec.commissionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('commission no is required');
  } else if (value.length > 12) {
    errors.push('commission no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLineCount(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkPriority(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaOffshoreCommission>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateEmeaOffshoreCommission(rec: Partial<EmeaOffshoreCommission>): string[] {
  const errors: string[] = [];
  checkCommissionNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkNetAmount(rec, errors);
  checkStatusCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLineCount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkEffectiveDate(rec, errors);
  checkContainerCount(rec, errors);
  checkPriority(rec, errors);
  checkPortOfLoading(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

