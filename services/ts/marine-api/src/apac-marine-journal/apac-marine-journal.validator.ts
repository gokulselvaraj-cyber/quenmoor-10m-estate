// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-journal - for the monthly bordereau

import { ApacMarineJournal } from './apac-marine-journal.model';

function checkJournalNo(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  const value = rec.journalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('journal no is required');
  } else if (value.length > 12) {
    errors.push('journal no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 10) {
    errors.push('marine ref must be at most 10 characters');
  }
}

function checkRemarks(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCargoClass(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSettlementDate(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPerilCode(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkRatePct(rec: Partial<ApacMarineJournal>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

export function validateApacMarineJournal(rec: Partial<ApacMarineJournal>): string[] {
  const errors: string[] = [];
  checkJournalNo(rec, errors);
  checkMarineRef(rec, errors);
  checkRemarks(rec, errors);
  checkCargoClass(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPerilCode(rec, errors);
  checkCreatedTs(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

