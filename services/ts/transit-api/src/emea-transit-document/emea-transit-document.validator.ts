// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-document - for the quarter-end accrual

import { EmeaTransitDocument } from './emea-transit-document.model';

function checkDocumentNo(rec: Partial<EmeaTransitDocument>, errors: string[]): void {
  const value = rec.documentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('document no is required');
  } else if (value.length > 12) {
    errors.push('document no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitDocument>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 12) {
    errors.push('transit ref must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaTransitDocument>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<EmeaTransitDocument>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaTransitDocument>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkQuantity(rec: Partial<EmeaTransitDocument>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaTransitDocument>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLienFlag(rec: Partial<EmeaTransitDocument>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContainerCount(rec: Partial<EmeaTransitDocument>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

export function validateEmeaTransitDocument(rec: Partial<EmeaTransitDocument>): string[] {
  const errors: string[] = [];
  checkDocumentNo(rec, errors);
  checkTransitRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkGrossAmount(rec, errors);
  checkExpiryDate(rec, errors);
  checkQuantity(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLienFlag(rec, errors);
  checkContainerCount(rec, errors);
  return errors;
}

