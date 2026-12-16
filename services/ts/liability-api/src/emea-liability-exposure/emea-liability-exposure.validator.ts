// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-exposure - when the surveyor report arrives

import { EmeaLiabilityExposure } from './emea-liability-exposure.model';

function checkExposureNo(rec: Partial<EmeaLiabilityExposure>, errors: string[]): void {
  const value = rec.exposureNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exposure no is required');
  } else if (value.length > 12) {
    errors.push('exposure no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityExposure>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaLiabilityExposure>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaLiabilityExposure>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaLiabilityExposure>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaLiabilityExposure>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaLiabilityExposure>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaLiabilityExposure>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaLiabilityExposure>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateEmeaLiabilityExposure(rec: Partial<EmeaLiabilityExposure>): string[] {
  const errors: string[] = [];
  checkExposureNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkReserveAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkSumInsured(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkQuantity(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

