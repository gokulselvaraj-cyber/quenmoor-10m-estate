// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-exposure - before it reaches the ledger

import { EmeaInlandExposure } from './emea-inland-exposure.model';

function checkExposureNo(rec: Partial<EmeaInlandExposure>, errors: string[]): void {
  const value = rec.exposureNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exposure no is required');
  } else if (value.length > 12) {
    errors.push('exposure no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandExposure>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaInlandExposure>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkNetAmount(rec: Partial<EmeaInlandExposure>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaInlandExposure>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaInlandExposure>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaInlandExposure>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaInlandExposure>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaInlandExposure>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaInlandExposure>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaInlandExposure>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaInlandExposure>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateEmeaInlandExposure(rec: Partial<EmeaInlandExposure>): string[] {
  const errors: string[] = [];
  checkExposureNo(rec, errors);
  checkInlandRef(rec, errors);
  checkLienFlag(rec, errors);
  checkNetAmount(rec, errors);
  checkTaxAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkStatusCode(rec, errors);
  checkCargoClass(rec, errors);
  checkCreatedBy(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkQuantity(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

