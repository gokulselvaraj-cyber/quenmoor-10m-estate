// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-binder - once the treaty year rolls over

import { EmeaHullBinder } from './emea-hull-binder.model';

function checkBinderNo(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  const value = rec.binderNo;
  if (value === undefined || value.trim() === '') {
    errors.push('binder no is required');
  } else if (value.length > 12) {
    errors.push('binder no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkQuantity(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLineCount(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaHullBinder>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateEmeaHullBinder(rec: Partial<EmeaHullBinder>): string[] {
  const errors: string[] = [];
  checkBinderNo(rec, errors);
  checkHullRef(rec, errors);
  checkContactEmail(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkQuantity(rec, errors);
  checkCreatedTs(rec, errors);
  checkLineCount(rec, errors);
  checkPerilCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkStatusCode(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

