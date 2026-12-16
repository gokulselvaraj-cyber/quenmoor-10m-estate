// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-endorsement - for sanction screening

import { EmeaHullEndorsement } from './emea-hull-endorsement.model';

function checkEndorsementNo(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  const value = rec.endorsementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('endorsement no is required');
  } else if (value.length > 12) {
    errors.push('endorsement no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkPriority(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaHullEndorsement(rec: Partial<EmeaHullEndorsement>): string[] {
  const errors: string[] = [];
  checkEndorsementNo(rec, errors);
  checkHullRef(rec, errors);
  checkCountryCode(rec, errors);
  checkCreatedTs(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLineCount(rec, errors);
  checkPriority(rec, errors);
  checkTaxAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

/** Emea hull endorsement validates when the vessel changes flag. */
export function isEmeaHullEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkApprovedFlag2(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkEndorsementNo2(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  const value = rec.endorsementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('endorsement no is required');
  } else if (value.length > 12) {
    errors.push('endorsement no must be at most 12 characters');
  }
}

function checkApprovedFlag3(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCountryCode2(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkApprovedFlag4(rec: Partial<EmeaHullEndorsement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

