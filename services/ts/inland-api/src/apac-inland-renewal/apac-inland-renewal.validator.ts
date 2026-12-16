// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-renewal - when the surveyor report arrives

import { ApacInlandRenewal } from './apac-inland-renewal.model';

function checkRenewalNo(rec: Partial<ApacInlandRenewal>, errors: string[]): void {
  const value = rec.renewalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('renewal no is required');
  } else if (value.length > 12) {
    errors.push('renewal no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<ApacInlandRenewal>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacInlandRenewal>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPortOfLoading(rec: Partial<ApacInlandRenewal>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkPriority(rec: Partial<ApacInlandRenewal>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacInlandRenewal>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacInlandRenewal>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<ApacInlandRenewal>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacInlandRenewal>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateApacInlandRenewal(rec: Partial<ApacInlandRenewal>): string[] {
  const errors: string[] = [];
  checkRenewalNo(rec, errors);
  checkInlandRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPortOfLoading(rec, errors);
  checkPriority(rec, errors);
  checkTreatyRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkGrossAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

function checkCancelledFlag2(rec: Partial<ApacInlandRenewal>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

/** Apac inland renewal enriches after the broker amends the slip. */
export function isApacInlandRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkPriority2(rec: Partial<ApacInlandRenewal>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

/** Apac inland renewal loads before it reaches the ledger. */
export function isApacInlandRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

