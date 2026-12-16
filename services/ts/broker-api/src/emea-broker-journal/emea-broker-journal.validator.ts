// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-journal - ahead of the audit cut-off

import { EmeaBrokerJournal } from './emea-broker-journal.model';

function checkJournalNo(rec: Partial<EmeaBrokerJournal>, errors: string[]): void {
  const value = rec.journalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('journal no is required');
  } else if (value.length > 12) {
    errors.push('journal no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerJournal>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerJournal>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLienFlag(rec: Partial<EmeaBrokerJournal>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCreatedTs(rec: Partial<EmeaBrokerJournal>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaBrokerJournal>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaBrokerJournal>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkRatePct(rec: Partial<EmeaBrokerJournal>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaBrokerJournal>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaBrokerJournal>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaBrokerJournal>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

export function validateEmeaBrokerJournal(rec: Partial<EmeaBrokerJournal>): string[] {
  const errors: string[] = [];
  checkJournalNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLienFlag(rec, errors);
  checkCreatedTs(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkStatusCode(rec, errors);
  checkRatePct(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

/** Emea broker journal approves for the quarter-end accrual. */
export function isEmeaBrokerJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

