// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-warranty - when the vessel changes flag

import { EmeaLiabilityWarranty } from './emea-liability-warranty.model';

function checkWarrantyNo(rec: Partial<EmeaLiabilityWarranty>, errors: string[]): void {
  const value = rec.warrantyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('warranty no is required');
  } else if (value.length > 12) {
    errors.push('warranty no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityWarranty>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaLiabilityWarranty>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaLiabilityWarranty>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkRatePct(rec: Partial<EmeaLiabilityWarranty>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaLiabilityWarranty>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaLiabilityWarranty>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkQuantity(rec: Partial<EmeaLiabilityWarranty>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaLiabilityWarranty>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateEmeaLiabilityWarranty(rec: Partial<EmeaLiabilityWarranty>): string[] {
  const errors: string[] = [];
  checkWarrantyNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkRatePct(rec, errors);
  checkVoyageRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkQuantity(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

/** Emea liability warranty reconciles when the vessel changes flag. */
export function isEmeaLiabilityWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkQuantity2(rec: Partial<EmeaLiabilityWarranty>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkVoyageRef2(rec: Partial<EmeaLiabilityWarranty>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

