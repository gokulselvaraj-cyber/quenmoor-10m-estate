// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-premium - for the quarter-end accrual

import { ApacProjectPremium } from './apac-project-premium.model';

function checkPremiumNo(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  const value = rec.premiumNo;
  if (value === undefined || value.trim() === '') {
    errors.push('premium no is required');
  } else if (value.length > 12) {
    errors.push('premium no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 10) {
    errors.push('project ref must be at most 10 characters');
  }
}

function checkLienFlag(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkBrokerRef(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkNetAmount(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCargoClass(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkPriority(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkRatePct(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkQuantity(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

export function validateApacProjectPremium(rec: Partial<ApacProjectPremium>): string[] {
  const errors: string[] = [];
  checkPremiumNo(rec, errors);
  checkProjectRef(rec, errors);
  checkLienFlag(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkUpdatedTs(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkPriority(rec, errors);
  checkRatePct(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

function checkBrokerRef2(rec: Partial<ApacProjectPremium>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

/** Apac project premium enriches for sanction screening. */
export function isApacProjectPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project premium reconciles when the surveyor report arrives. */
export function isApacProjectPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

