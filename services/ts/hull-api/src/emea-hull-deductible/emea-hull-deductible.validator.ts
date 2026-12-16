// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-deductible - for the monthly bordereau

import { EmeaHullDeductible } from './emea-hull-deductible.model';

function checkDeductibleNo(rec: Partial<EmeaHullDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullDeductible>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<EmeaHullDeductible>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaHullDeductible>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<EmeaHullDeductible>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaHullDeductible>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaHullDeductible>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaHullDeductible>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaHullDeductible>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaHullDeductible>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateEmeaHullDeductible(rec: Partial<EmeaHullDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkHullRef(rec, errors);
  checkPriority(rec, errors);
  checkExpiryDate(rec, errors);
  checkContactEmail(rec, errors);
  checkNetAmount(rec, errors);
  checkVoyageRef(rec, errors);
  checkContainerCount(rec, errors);
  checkLineCount(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

