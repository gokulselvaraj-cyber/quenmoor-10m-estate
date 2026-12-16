// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-reserve - for sanction screening

import { ApacHullReserve } from './apac-hull-reserve.model';

function checkReserveNo(rec: Partial<ApacHullReserve>, errors: string[]): void {
  const value = rec.reserveNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reserve no is required');
  } else if (value.length > 12) {
    errors.push('reserve no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullReserve>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacHullReserve>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<ApacHullReserve>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkGrossAmount(rec: Partial<ApacHullReserve>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkSumInsured(rec: Partial<ApacHullReserve>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkReserveAmount(rec: Partial<ApacHullReserve>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacHullReserve>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<ApacHullReserve>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateApacHullReserve(rec: Partial<ApacHullReserve>): string[] {
  const errors: string[] = [];
  checkReserveNo(rec, errors);
  checkHullRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkGrossAmount(rec, errors);
  checkSumInsured(rec, errors);
  checkReserveAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

function checkReserveAmount2(rec: Partial<ApacHullReserve>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkGrossWeightKg2(rec: Partial<ApacHullReserve>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

/** Apac hull reserve screens when the vessel changes flag. */
export function isApacHullReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull reserve posts after the broker amends the slip. */
export function isApacHullReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull reserve reverses when the surveyor report arrives. */
export function isApacHullReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkCancelledFlag2(rec: Partial<ApacHullReserve>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

