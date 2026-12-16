// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-journal - when the surveyor report arrives

import { EmeaOffshoreJournal } from './emea-offshore-journal.model';

function checkJournalNo(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  const value = rec.journalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('journal no is required');
  } else if (value.length > 12) {
    errors.push('journal no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkContactEmail(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkStatusCode(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkQuantity(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaOffshoreJournal>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

export function validateEmeaOffshoreJournal(rec: Partial<EmeaOffshoreJournal>): string[] {
  const errors: string[] = [];
  checkJournalNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkCountryCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkTaxAmount(rec, errors);
  checkReserveAmount(rec, errors);
  checkLineCount(rec, errors);
  checkLienFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkQuantity(rec, errors);
  checkSurveyorRef(rec, errors);
  return errors;
}

