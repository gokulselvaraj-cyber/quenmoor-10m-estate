// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-condition - after the broker amends the slip

import { ApacHullCondition } from './apac-hull-condition.model';

function checkConditionNo(rec: Partial<ApacHullCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullCondition>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacHullCondition>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacHullCondition>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacHullCondition>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<ApacHullCondition>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<ApacHullCondition>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkQuantity(rec: Partial<ApacHullCondition>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkLineCount(rec: Partial<ApacHullCondition>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacHullCondition>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPriority(rec: Partial<ApacHullCondition>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkBrokerRef(rec: Partial<ApacHullCondition>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateApacHullCondition(rec: Partial<ApacHullCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkHullRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkCargoClass(rec, errors);
  checkExpiryDate(rec, errors);
  checkCreatedTs(rec, errors);
  checkApprovedFlag(rec, errors);
  checkQuantity(rec, errors);
  checkLineCount(rec, errors);
  checkLienFlag(rec, errors);
  checkPriority(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

