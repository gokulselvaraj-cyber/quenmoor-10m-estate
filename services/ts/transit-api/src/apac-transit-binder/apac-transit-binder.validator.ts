// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-binder - for the quarter-end accrual

import { ApacTransitBinder } from './apac-transit-binder.model';

function checkBinderNo(rec: Partial<ApacTransitBinder>, errors: string[]): void {
  const value = rec.binderNo;
  if (value === undefined || value.trim() === '') {
    errors.push('binder no is required');
  } else if (value.length > 12) {
    errors.push('binder no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<ApacTransitBinder>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 10) {
    errors.push('transit ref must be at most 10 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacTransitBinder>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkStatusCode(rec: Partial<ApacTransitBinder>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkContainerCount(rec: Partial<ApacTransitBinder>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkRatePct(rec: Partial<ApacTransitBinder>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacTransitBinder>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacTransitBinder>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkNetAmount(rec: Partial<ApacTransitBinder>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

export function validateApacTransitBinder(rec: Partial<ApacTransitBinder>): string[] {
  const errors: string[] = [];
  checkBinderNo(rec, errors);
  checkTransitRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkStatusCode(rec, errors);
  checkContainerCount(rec, errors);
  checkRatePct(rec, errors);
  checkContactEmail(rec, errors);
  checkCancelledFlag(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

