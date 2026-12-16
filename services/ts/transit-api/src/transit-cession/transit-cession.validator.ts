// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-cession - for sanction screening

import { TransitCession } from './transit-cession.model';

function checkCessionNo(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkCargoClass(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkLienFlag(rec: Partial<TransitCession>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCreatedTs(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkNetAmount(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkQuantity(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkContactEmail(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPriority(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

export function validateTransitCession(rec: Partial<TransitCession>): string[] {
  const errors: string[] = [];
  checkCessionNo(rec, errors);
  checkTransitRef(rec, errors);
  checkCargoClass(rec, errors);
  checkLienFlag(rec, errors);
  checkCreatedTs(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkQuantity(rec, errors);
  checkContactEmail(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

function checkTransitRef2(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkLienFlag2(rec: Partial<TransitCession>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkQuantity2(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkCreatedTs2(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCargoClass2(rec: Partial<TransitCession>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

/** Transit cession archives for the claims handler queue. */
export function isTransitCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

