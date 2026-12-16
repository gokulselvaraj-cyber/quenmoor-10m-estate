// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-bordereau - so finance can reconcile

import { ApacInlandBordereau } from './apac-inland-bordereau.model';

function checkBordereauNo(rec: Partial<ApacInlandBordereau>, errors: string[]): void {
  const value = rec.bordereauNo;
  if (value === undefined || value.trim() === '') {
    errors.push('bordereau no is required');
  } else if (value.length > 12) {
    errors.push('bordereau no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<ApacInlandBordereau>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacInlandBordereau>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCargoClass(rec: Partial<ApacInlandBordereau>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkSumInsured(rec: Partial<ApacInlandBordereau>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCreatedTs(rec: Partial<ApacInlandBordereau>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<ApacInlandBordereau>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacInlandBordereau>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkInsuredName(rec: Partial<ApacInlandBordereau>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkContainerCount(rec: Partial<ApacInlandBordereau>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

export function validateApacInlandBordereau(rec: Partial<ApacInlandBordereau>): string[] {
  const errors: string[] = [];
  checkBordereauNo(rec, errors);
  checkInlandRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkSumInsured(rec, errors);
  checkCreatedTs(rec, errors);
  checkCreatedBy(rec, errors);
  checkCancelledFlag(rec, errors);
  checkInsuredName(rec, errors);
  checkContainerCount(rec, errors);
  return errors;
}

