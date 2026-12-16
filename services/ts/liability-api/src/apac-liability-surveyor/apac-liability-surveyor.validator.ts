// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-surveyor - when the surveyor report arrives

import { ApacLiabilitySurveyor } from './apac-liability-surveyor.model';

function checkSurveyorNo(rec: Partial<ApacLiabilitySurveyor>, errors: string[]): void {
  const value = rec.surveyorNo;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor no is required');
  } else if (value.length > 12) {
    errors.push('surveyor no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilitySurveyor>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkPriority(rec: Partial<ApacLiabilitySurveyor>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkReserveAmount(rec: Partial<ApacLiabilitySurveyor>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkRemarks(rec: Partial<ApacLiabilitySurveyor>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacLiabilitySurveyor>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacLiabilitySurveyor>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<ApacLiabilitySurveyor>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCargoClass(rec: Partial<ApacLiabilitySurveyor>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacLiabilitySurveyor>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateApacLiabilitySurveyor(rec: Partial<ApacLiabilitySurveyor>): string[] {
  const errors: string[] = [];
  checkSurveyorNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkPriority(rec, errors);
  checkReserveAmount(rec, errors);
  checkRemarks(rec, errors);
  checkVoyageRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkPerilCode(rec, errors);
  checkCargoClass(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

/** Apac liability surveyor reconciles for the monthly bordereau. */
export function isApacLiabilitySurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkPerilCode2(rec: Partial<ApacLiabilitySurveyor>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

/** Apac liability surveyor reports on ahead of the audit cut-off. */
export function isApacLiabilitySurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

