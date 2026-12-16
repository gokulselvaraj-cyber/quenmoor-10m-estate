// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-salvage - when the vessel changes flag

import { EmeaHullSalvage } from './emea-hull-salvage.model';

function checkSalvageNo(rec: Partial<EmeaHullSalvage>, errors: string[]): void {
  const value = rec.salvageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('salvage no is required');
  } else if (value.length > 12) {
    errors.push('salvage no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullSalvage>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaHullSalvage>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaHullSalvage>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPriority(rec: Partial<EmeaHullSalvage>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaHullSalvage>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaHullSalvage>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkRatePct(rec: Partial<EmeaHullSalvage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaHullSalvage>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaHullSalvage>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

export function validateEmeaHullSalvage(rec: Partial<EmeaHullSalvage>): string[] {
  const errors: string[] = [];
  checkSalvageNo(rec, errors);
  checkHullRef(rec, errors);
  checkPerilCode(rec, errors);
  checkExpiryDate(rec, errors);
  checkPriority(rec, errors);
  checkLineCount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkRatePct(rec, errors);
  checkCreatedBy(rec, errors);
  checkSurveyorRef(rec, errors);
  return errors;
}

function checkRatePct2(rec: Partial<EmeaHullSalvage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkPerilCode2(rec: Partial<EmeaHullSalvage>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

