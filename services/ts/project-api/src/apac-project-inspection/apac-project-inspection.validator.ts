// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-inspection - when the surveyor report arrives

import { ApacProjectInspection } from './apac-project-inspection.model';

function checkInspectionNo(rec: Partial<ApacProjectInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ApacProjectInspection>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 16) {
    errors.push('project ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacProjectInspection>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCreatedTs(rec: Partial<ApacProjectInspection>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<ApacProjectInspection>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<ApacProjectInspection>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacProjectInspection>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacProjectInspection>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacProjectInspection>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

export function validateApacProjectInspection(rec: Partial<ApacProjectInspection>): string[] {
  const errors: string[] = [];
  checkInspectionNo(rec, errors);
  checkProjectRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCreatedTs(rec, errors);
  checkReserveAmount(rec, errors);
  checkGrossAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkExpiryDate(rec, errors);
  return errors;
}

