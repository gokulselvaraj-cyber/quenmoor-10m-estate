// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-journal - after the broker amends the slip

import { EmeaInlandJournal } from './emea-inland-journal.model';

function checkJournalNo(rec: Partial<EmeaInlandJournal>, errors: string[]): void {
  const value = rec.journalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('journal no is required');
  } else if (value.length > 12) {
    errors.push('journal no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandJournal>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<EmeaInlandJournal>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaInlandJournal>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaInlandJournal>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaInlandJournal>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkLineCount(rec: Partial<EmeaInlandJournal>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaInlandJournal>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaInlandJournal>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkRemarks(rec: Partial<EmeaInlandJournal>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkRatePct(rec: Partial<EmeaInlandJournal>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaInlandJournal>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaInlandJournal(rec: Partial<EmeaInlandJournal>): string[] {
  const errors: string[] = [];
  checkJournalNo(rec, errors);
  checkInlandRef(rec, errors);
  checkPriority(rec, errors);
  checkCurrencyCode(rec, errors);
  checkContainerCount(rec, errors);
  checkBrokerRef(rec, errors);
  checkLineCount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCountryCode(rec, errors);
  checkRemarks(rec, errors);
  checkRatePct(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

