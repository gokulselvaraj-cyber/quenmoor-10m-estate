// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-accumulation - for the claims handler queue

import { EmeaLiabilityAccumulation } from './emea-liability-accumulation.model';

function checkAccumulationNo(rec: Partial<EmeaLiabilityAccumulation>, errors: string[]): void {
  const value = rec.accumulationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('accumulation no is required');
  } else if (value.length > 12) {
    errors.push('accumulation no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityAccumulation>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaLiabilityAccumulation>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaLiabilityAccumulation>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<EmeaLiabilityAccumulation>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<EmeaLiabilityAccumulation>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaLiabilityAccumulation>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaLiabilityAccumulation>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityAccumulation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSumInsured(rec: Partial<EmeaLiabilityAccumulation>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

export function validateEmeaLiabilityAccumulation(rec: Partial<EmeaLiabilityAccumulation>): string[] {
  const errors: string[] = [];
  checkAccumulationNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCreatedTs(rec, errors);
  checkEffectiveDate(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkSumInsured(rec, errors);
  return errors;
}

