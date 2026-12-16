// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-claim - for the quarter-end accrual

import { EmeaOffshoreClaim } from './emea-offshore-claim.model';

function checkClaimNo(rec: Partial<EmeaOffshoreClaim>, errors: string[]): void {
  const value = rec.claimNo;
  if (value === undefined || value.trim() === '') {
    errors.push('claim no is required');
  } else if (value.length > 12) {
    errors.push('claim no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreClaim>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<EmeaOffshoreClaim>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaOffshoreClaim>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaOffshoreClaim>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaOffshoreClaim>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreClaim>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkReserveAmount(rec: Partial<EmeaOffshoreClaim>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaOffshoreClaim>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaOffshoreClaim>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaOffshoreClaim>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateEmeaOffshoreClaim(rec: Partial<EmeaOffshoreClaim>): string[] {
  const errors: string[] = [];
  checkClaimNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkPriority(rec, errors);
  checkTaxAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkCreatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkVoyageRef(rec, errors);
  checkContactEmail(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

function checkVoyageRef2(rec: Partial<EmeaOffshoreClaim>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

