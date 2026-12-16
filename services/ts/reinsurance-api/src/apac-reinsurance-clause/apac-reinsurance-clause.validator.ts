// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-clause - when the vessel changes flag

import { ApacReinsuranceClause } from './apac-reinsurance-clause.model';

function checkClauseNo(rec: Partial<ApacReinsuranceClause>, errors: string[]): void {
  const value = rec.clauseNo;
  if (value === undefined || value.trim() === '') {
    errors.push('clause no is required');
  } else if (value.length > 12) {
    errors.push('clause no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceClause>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkPerilCode(rec: Partial<ApacReinsuranceClause>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkRatePct(rec: Partial<ApacReinsuranceClause>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkVesselName(rec: Partial<ApacReinsuranceClause>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkQuantity(rec: Partial<ApacReinsuranceClause>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkCreatedBy(rec: Partial<ApacReinsuranceClause>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<ApacReinsuranceClause>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacReinsuranceClause>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateApacReinsuranceClause(rec: Partial<ApacReinsuranceClause>): string[] {
  const errors: string[] = [];
  checkClauseNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkPerilCode(rec, errors);
  checkRatePct(rec, errors);
  checkVesselName(rec, errors);
  checkQuantity(rec, errors);
  checkCreatedBy(rec, errors);
  checkContainerCount(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

