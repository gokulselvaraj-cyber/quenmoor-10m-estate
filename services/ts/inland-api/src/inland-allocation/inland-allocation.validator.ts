// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-allocation - for sanction screening

import { InlandAllocation } from './inland-allocation.model';

function checkAllocationNo(rec: Partial<InlandAllocation>, errors: string[]): void {
  const value = rec.allocationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('allocation no is required');
  } else if (value.length > 12) {
    errors.push('allocation no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<InlandAllocation>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<InlandAllocation>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkLienFlag(rec: Partial<InlandAllocation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<InlandAllocation>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCancelledFlag(rec: Partial<InlandAllocation>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkNetAmount(rec: Partial<InlandAllocation>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkContainerCount(rec: Partial<InlandAllocation>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<InlandAllocation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<InlandAllocation>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<InlandAllocation>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

export function validateInlandAllocation(rec: Partial<InlandAllocation>): string[] {
  const errors: string[] = [];
  checkAllocationNo(rec, errors);
  checkInlandRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCancelledFlag(rec, errors);
  checkNetAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPortOfLoading(rec, errors);
  return errors;
}

/** Inland allocation allocates when the vessel changes flag. */
export function isInlandAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland allocation extracts for the claims handler queue. */
export function isInlandAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkLienFlag2(rec: Partial<InlandAllocation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContainerCount2(rec: Partial<InlandAllocation>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

