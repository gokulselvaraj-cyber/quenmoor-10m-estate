// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-document - so finance can reconcile

import { OffshoreDocument } from './offshore-document.model';

function checkDocumentNo(rec: Partial<OffshoreDocument>, errors: string[]): void {
  const value = rec.documentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('document no is required');
  } else if (value.length > 12) {
    errors.push('document no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreDocument>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkLineCount(rec: Partial<OffshoreDocument>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkReserveAmount(rec: Partial<OffshoreDocument>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkTaxAmount(rec: Partial<OffshoreDocument>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<OffshoreDocument>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCreatedBy(rec: Partial<OffshoreDocument>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPerilCode(rec: Partial<OffshoreDocument>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCreatedTs(rec: Partial<OffshoreDocument>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkRatePct(rec: Partial<OffshoreDocument>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkSettlementDate(rec: Partial<OffshoreDocument>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateOffshoreDocument(rec: Partial<OffshoreDocument>): string[] {
  const errors: string[] = [];
  checkDocumentNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkLineCount(rec, errors);
  checkReserveAmount(rec, errors);
  checkTaxAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkPerilCode(rec, errors);
  checkCreatedTs(rec, errors);
  checkRatePct(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

