// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-deductible - once the treaty year rolls over

import { ApacProjectDeductible } from './apac-project-deductible.model';

function checkDeductibleNo(rec: Partial<ApacProjectDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ApacProjectDeductible>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 16) {
    errors.push('project ref must be at most 16 characters');
  }
}

function checkNetAmount(rec: Partial<ApacProjectDeductible>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkPerilCode(rec: Partial<ApacProjectDeductible>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacProjectDeductible>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkVoyageRef(rec: Partial<ApacProjectDeductible>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCountryCode(rec: Partial<ApacProjectDeductible>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacProjectDeductible>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacProjectDeductible>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateApacProjectDeductible(rec: Partial<ApacProjectDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkProjectRef(rec, errors);
  checkNetAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkVoyageRef(rec, errors);
  checkCountryCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

/** Apac project deductible validates after the broker amends the slip. */
export function isApacProjectDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

