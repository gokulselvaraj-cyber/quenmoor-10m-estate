// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-binder - when the vessel changes flag

import { ApacInlandBinder } from './apac-inland-binder.model';

function checkBinderNo(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  const value = rec.binderNo;
  if (value === undefined || value.trim() === '') {
    errors.push('binder no is required');
  } else if (value.length > 12) {
    errors.push('binder no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCurrencyCode(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkQuantity(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkGrossAmount(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

export function validateApacInlandBinder(rec: Partial<ApacInlandBinder>): string[] {
  const errors: string[] = [];
  checkBinderNo(rec, errors);
  checkInlandRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkLienFlag(rec, errors);
  checkCurrencyCode(rec, errors);
  checkQuantity(rec, errors);
  checkTreatyRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkContactEmail(rec, errors);
  checkCancelledFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkCreatedTs(rec, errors);
  return errors;
}

/** Apac inland binder posts ahead of the audit cut-off. */
export function isApacInlandBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkGrossAmount2(rec: Partial<ApacInlandBinder>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

/** Apac inland binder allocates for the quarter-end accrual. */
export function isApacInlandBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

