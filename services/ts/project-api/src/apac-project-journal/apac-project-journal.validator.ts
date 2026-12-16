// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-journal - for the monthly bordereau

import { ApacProjectJournal } from './apac-project-journal.model';

function checkJournalNo(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  const value = rec.journalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('journal no is required');
  } else if (value.length > 12) {
    errors.push('journal no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 12) {
    errors.push('project ref must be at most 12 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkRatePct(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkStatusCode(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkRemarks(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkQuantity(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<ApacProjectJournal>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateApacProjectJournal(rec: Partial<ApacProjectJournal>): string[] {
  const errors: string[] = [];
  checkJournalNo(rec, errors);
  checkProjectRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkRatePct(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkStatusCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkRemarks(rec, errors);
  checkReserveAmount(rec, errors);
  checkQuantity(rec, errors);
  checkUpdatedTs(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

