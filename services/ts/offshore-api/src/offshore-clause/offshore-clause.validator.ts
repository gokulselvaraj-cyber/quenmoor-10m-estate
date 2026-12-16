// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-clause - for the nightly close

import { OffshoreClause } from './offshore-clause.model';

function checkClauseNo(rec: Partial<OffshoreClause>, errors: string[]): void {
  const value = rec.clauseNo;
  if (value === undefined || value.trim() === '') {
    errors.push('clause no is required');
  } else if (value.length > 12) {
    errors.push('clause no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreClause>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkGrossWeightKg(rec: Partial<OffshoreClause>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkGrossAmount(rec: Partial<OffshoreClause>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkTaxAmount(rec: Partial<OffshoreClause>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkLienFlag(rec: Partial<OffshoreClause>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSumInsured(rec: Partial<OffshoreClause>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkQuantity(rec: Partial<OffshoreClause>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkReserveAmount(rec: Partial<OffshoreClause>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<OffshoreClause>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

export function validateOffshoreClause(rec: Partial<OffshoreClause>): string[] {
  const errors: string[] = [];
  checkClauseNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkGrossAmount(rec, errors);
  checkTaxAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkSumInsured(rec, errors);
  checkQuantity(rec, errors);
  checkReserveAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  return errors;
}

