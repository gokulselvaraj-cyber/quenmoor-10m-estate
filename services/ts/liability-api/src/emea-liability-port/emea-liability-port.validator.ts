// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-port - after the broker amends the slip

import { EmeaLiabilityPort } from './emea-liability-port.model';

function checkPortNo(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  const value = rec.portNo;
  if (value === undefined || value.trim() === '') {
    errors.push('port no is required');
  } else if (value.length > 12) {
    errors.push('port no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkContactEmail(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCreatedBy(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkStatusCode(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateEmeaLiabilityPort(rec: Partial<EmeaLiabilityPort>): string[] {
  const errors: string[] = [];
  checkPortNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkContactEmail(rec, errors);
  checkPerilCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkPriority(rec, errors);
  checkApprovedFlag(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

function checkPerilCode2(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCreatedBy2(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPriority2(rec: Partial<EmeaLiabilityPort>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

