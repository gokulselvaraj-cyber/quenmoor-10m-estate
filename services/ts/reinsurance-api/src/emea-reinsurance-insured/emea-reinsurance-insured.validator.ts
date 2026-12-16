// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-insured - when the surveyor report arrives

import { EmeaReinsuranceInsured } from './emea-reinsurance-insured.model';

function checkInsuredNo(rec: Partial<EmeaReinsuranceInsured>, errors: string[]): void {
  const value = rec.insuredNo;
  if (value === undefined || value.trim() === '') {
    errors.push('insured no is required');
  } else if (value.length > 12) {
    errors.push('insured no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceInsured>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 10) {
    errors.push('reinsurance ref must be at most 10 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaReinsuranceInsured>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaReinsuranceInsured>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<EmeaReinsuranceInsured>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaReinsuranceInsured>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLineCount(rec: Partial<EmeaReinsuranceInsured>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaReinsuranceInsured>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaReinsuranceInsured>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkTaxAmount(rec: Partial<EmeaReinsuranceInsured>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

export function validateEmeaReinsuranceInsured(rec: Partial<EmeaReinsuranceInsured>): string[] {
  const errors: string[] = [];
  checkInsuredNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkPerilCode(rec, errors);
  checkLienFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkLineCount(rec, errors);
  checkQuantity(rec, errors);
  checkCancelledFlag(rec, errors);
  checkTaxAmount(rec, errors);
  return errors;
}

