// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-condition - for sanction screening

import { EmeaMarineCondition } from './emea-marine-condition.model';

function checkConditionNo(rec: Partial<EmeaMarineCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineCondition>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<EmeaMarineCondition>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaMarineCondition>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaMarineCondition>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaMarineCondition>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPriority(rec: Partial<EmeaMarineCondition>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaMarineCondition>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<EmeaMarineCondition>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateEmeaMarineCondition(rec: Partial<EmeaMarineCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkMarineRef(rec, errors);
  checkVesselName(rec, errors);
  checkStatusCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPriority(rec, errors);
  checkLienFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

