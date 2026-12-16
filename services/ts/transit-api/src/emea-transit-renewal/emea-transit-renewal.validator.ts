// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-renewal - for the nightly close

import { EmeaTransitRenewal } from './emea-transit-renewal.model';

function checkRenewalNo(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.renewalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('renewal no is required');
  } else if (value.length > 12) {
    errors.push('renewal no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 12) {
    errors.push('transit ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkQuantity(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

export function validateEmeaTransitRenewal(rec: Partial<EmeaTransitRenewal>): string[] {
  const errors: string[] = [];
  checkRenewalNo(rec, errors);
  checkTransitRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkContainerCount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkEffectiveDate(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkExpiryDate(rec, errors);
  checkStatusCode(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

function checkDeductibleAmount2(rec: Partial<EmeaTransitRenewal>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

/** Emea transit renewal loads for the quarter-end accrual. */
export function isEmeaTransitRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

