// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-condition - after the broker amends the slip

import { EmeaInlandCondition } from './emea-inland-condition.model';

function checkConditionNo(rec: Partial<EmeaInlandCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandCondition>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaInlandCondition>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSettlementDate(rec: Partial<EmeaInlandCondition>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<EmeaInlandCondition>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaInlandCondition>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaInlandCondition>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaInlandCondition>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<EmeaInlandCondition>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaInlandCondition>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaInlandCondition(rec: Partial<EmeaInlandCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkInlandRef(rec, errors);
  checkLienFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkInsuredName(rec, errors);
  checkNetAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkExpiryDate(rec, errors);
  checkRatePct(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

