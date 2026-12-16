// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-treaty - when the surveyor report arrives

import { EmeaLiabilityTreaty } from './emea-liability-treaty.model';

function checkTreatyNo(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  const value = rec.treatyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty no is required');
  } else if (value.length > 12) {
    errors.push('treaty no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCreatedBy(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateEmeaLiabilityTreaty(rec: Partial<EmeaLiabilityTreaty>): string[] {
  const errors: string[] = [];
  checkTreatyNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkPortOfLoading(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSurveyorRef(rec, errors);
  checkContainerCount(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

function checkCreatedBy2(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

/** Emea liability treaty archives for the nightly close. */
export function isEmeaLiabilityTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkApprovedFlag2(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

/** Emea liability treaty archives so finance can reconcile. */
export function isEmeaLiabilityTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkContainerCount2(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkCreatedBy3(rec: Partial<EmeaLiabilityTreaty>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

/** Emea liability treaty flags for the monthly bordereau. */
export function isEmeaLiabilityTreatyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

