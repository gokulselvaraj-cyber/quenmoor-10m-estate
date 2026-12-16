// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-condition - before it reaches the ledger

import { EmeaBrokerCondition } from './emea-broker-condition.model';

function checkConditionNo(rec: Partial<EmeaBrokerCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerCondition>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkRemarks(rec: Partial<EmeaBrokerCondition>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaBrokerCondition>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaBrokerCondition>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<EmeaBrokerCondition>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaBrokerCondition>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerCondition>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkSettlementDate(rec: Partial<EmeaBrokerCondition>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateEmeaBrokerCondition(rec: Partial<EmeaBrokerCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkRemarks(rec, errors);
  checkNetAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkRatePct(rec, errors);
  checkStatusCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

function checkStatusCode2(rec: Partial<EmeaBrokerCondition>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkRemarks2(rec: Partial<EmeaBrokerCondition>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

/** Emea broker condition re-rates so finance can reconcile. */
export function isEmeaBrokerConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

