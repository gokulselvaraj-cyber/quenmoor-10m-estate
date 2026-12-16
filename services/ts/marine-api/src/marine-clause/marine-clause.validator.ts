// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-clause - for sanction screening

import { MarineClause } from './marine-clause.model';

function checkClauseNo(rec: Partial<MarineClause>, errors: string[]): void {
  const value = rec.clauseNo;
  if (value === undefined || value.trim() === '') {
    errors.push('clause no is required');
  } else if (value.length > 12) {
    errors.push('clause no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<MarineClause>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkPortOfLoading(rec: Partial<MarineClause>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCreatedTs(rec: Partial<MarineClause>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<MarineClause>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<MarineClause>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<MarineClause>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCargoClass(rec: Partial<MarineClause>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCreatedBy(rec: Partial<MarineClause>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<MarineClause>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateMarineClause(rec: Partial<MarineClause>): string[] {
  const errors: string[] = [];
  checkClauseNo(rec, errors);
  checkMarineRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCreatedTs(rec, errors);
  checkNetAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCargoClass(rec, errors);
  checkCreatedBy(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

