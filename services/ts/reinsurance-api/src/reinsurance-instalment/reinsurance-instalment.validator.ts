// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-instalment - when the vessel changes flag

import { ReinsuranceInstalment } from './reinsurance-instalment.model';

function checkInstalmentNo(rec: Partial<ReinsuranceInstalment>, errors: string[]): void {
  const value = rec.instalmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('instalment no is required');
  } else if (value.length > 12) {
    errors.push('instalment no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceInstalment>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkContainerCount(rec: Partial<ReinsuranceInstalment>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ReinsuranceInstalment>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkLienFlag(rec: Partial<ReinsuranceInstalment>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkTaxAmount(rec: Partial<ReinsuranceInstalment>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkContactEmail(rec: Partial<ReinsuranceInstalment>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkStatusCode(rec: Partial<ReinsuranceInstalment>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCreatedBy(rec: Partial<ReinsuranceInstalment>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateReinsuranceInstalment(rec: Partial<ReinsuranceInstalment>): string[] {
  const errors: string[] = [];
  checkInstalmentNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkContainerCount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkContactEmail(rec, errors);
  checkStatusCode(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

