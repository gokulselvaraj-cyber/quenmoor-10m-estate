// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-cancellation - once the treaty year rolls over

import { EmeaBrokerCancellation } from './emea-broker-cancellation.model';

function checkCancellationNo(rec: Partial<EmeaBrokerCancellation>, errors: string[]): void {
  const value = rec.cancellationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cancellation no is required');
  } else if (value.length > 12) {
    errors.push('cancellation no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerCancellation>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaBrokerCancellation>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkRemarks(rec: Partial<EmeaBrokerCancellation>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLineCount(rec: Partial<EmeaBrokerCancellation>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaBrokerCancellation>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<EmeaBrokerCancellation>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaBrokerCancellation>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaBrokerCancellation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<EmeaBrokerCancellation>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaBrokerCancellation>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateEmeaBrokerCancellation(rec: Partial<EmeaBrokerCancellation>): string[] {
  const errors: string[] = [];
  checkCancellationNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkRemarks(rec, errors);
  checkLineCount(rec, errors);
  checkSettlementDate(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCountryCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

