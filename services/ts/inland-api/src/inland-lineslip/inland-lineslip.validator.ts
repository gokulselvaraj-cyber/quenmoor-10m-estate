// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-lineslip - when the vessel changes flag

import { InlandLineslip } from './inland-lineslip.model';

function checkLineslipNo(rec: Partial<InlandLineslip>, errors: string[]): void {
  const value = rec.lineslipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('lineslip no is required');
  } else if (value.length > 12) {
    errors.push('lineslip no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<InlandLineslip>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<InlandLineslip>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPriority(rec: Partial<InlandLineslip>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkBrokerRef(rec: Partial<InlandLineslip>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkStatusCode(rec: Partial<InlandLineslip>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCancelledFlag(rec: Partial<InlandLineslip>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLineCount(rec: Partial<InlandLineslip>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkNetAmount(rec: Partial<InlandLineslip>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

export function validateInlandLineslip(rec: Partial<InlandLineslip>): string[] {
  const errors: string[] = [];
  checkLineslipNo(rec, errors);
  checkInlandRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPriority(rec, errors);
  checkBrokerRef(rec, errors);
  checkStatusCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLineCount(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

