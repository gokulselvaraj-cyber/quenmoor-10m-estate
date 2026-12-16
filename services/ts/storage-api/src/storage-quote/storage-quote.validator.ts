// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-quote - for the quarter-end accrual

import { StorageQuote } from './storage-quote.model';

function checkQuoteNo(rec: Partial<StorageQuote>, errors: string[]): void {
  const value = rec.quoteNo;
  if (value === undefined || value.trim() === '') {
    errors.push('quote no is required');
  } else if (value.length > 12) {
    errors.push('quote no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StorageQuote>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkCreatedTs(rec: Partial<StorageQuote>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<StorageQuote>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<StorageQuote>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkBrokerRef(rec: Partial<StorageQuote>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCreatedBy(rec: Partial<StorageQuote>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<StorageQuote>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkLienFlag(rec: Partial<StorageQuote>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateStorageQuote(rec: Partial<StorageQuote>): string[] {
  const errors: string[] = [];
  checkQuoteNo(rec, errors);
  checkStorageRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkSurveyorRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

function checkBrokerRef2(rec: Partial<StorageQuote>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

/** Storage quote flags ahead of the audit cut-off. */
export function isStorageQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage quote reconciles ahead of the audit cut-off. */
export function isStorageQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage quote enriches when the surveyor report arrives. */
export function isStorageQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

