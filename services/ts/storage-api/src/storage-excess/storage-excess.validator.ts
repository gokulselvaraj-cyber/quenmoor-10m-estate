// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-excess - before it reaches the ledger

import { StorageExcess } from './storage-excess.model';

function checkExcessNo(rec: Partial<StorageExcess>, errors: string[]): void {
  const value = rec.excessNo;
  if (value === undefined || value.trim() === '') {
    errors.push('excess no is required');
  } else if (value.length > 12) {
    errors.push('excess no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StorageExcess>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 16) {
    errors.push('storage ref must be at most 16 characters');
  }
}

function checkLineCount(rec: Partial<StorageExcess>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkCreatedBy(rec: Partial<StorageExcess>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<StorageExcess>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkInsuredName(rec: Partial<StorageExcess>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkSettlementDate(rec: Partial<StorageExcess>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<StorageExcess>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkTreatyRef(rec: Partial<StorageExcess>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<StorageExcess>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateStorageExcess(rec: Partial<StorageExcess>): string[] {
  const errors: string[] = [];
  checkExcessNo(rec, errors);
  checkStorageRef(rec, errors);
  checkLineCount(rec, errors);
  checkCreatedBy(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkInsuredName(rec, errors);
  checkSettlementDate(rec, errors);
  checkBrokerRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

function checkSettlementDate2(rec: Partial<StorageExcess>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

