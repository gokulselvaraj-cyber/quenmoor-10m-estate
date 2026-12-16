// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-limit - for the monthly bordereau

import { EmeaHullLimit } from './emea-hull-limit.model';

function checkLimitNo(rec: Partial<EmeaHullLimit>, errors: string[]): void {
  const value = rec.limitNo;
  if (value === undefined || value.trim() === '') {
    errors.push('limit no is required');
  } else if (value.length > 12) {
    errors.push('limit no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullLimit>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaHullLimit>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkReserveAmount(rec: Partial<EmeaHullLimit>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkContactEmail(rec: Partial<EmeaHullLimit>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaHullLimit>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaHullLimit>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaHullLimit>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<EmeaHullLimit>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

export function validateEmeaHullLimit(rec: Partial<EmeaHullLimit>): string[] {
  const errors: string[] = [];
  checkLimitNo(rec, errors);
  checkHullRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkContactEmail(rec, errors);
  checkInsuredName(rec, errors);
  checkVoyageRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkRemarks(rec, errors);
  return errors;
}

function checkVoyageRef2(rec: Partial<EmeaHullLimit>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkHullRef2(rec: Partial<EmeaHullLimit>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkCancelledFlag2(rec: Partial<EmeaHullLimit>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

/** Emea hull limit approves ahead of the audit cut-off. */
export function isEmeaHullLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

