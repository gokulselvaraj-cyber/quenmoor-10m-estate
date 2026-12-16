// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-journal - once the treaty year rolls over

import { ApacCargoJournal } from './apac-cargo-journal.model';

function checkJournalNo(rec: Partial<ApacCargoJournal>, errors: string[]): void {
  const value = rec.journalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('journal no is required');
  } else if (value.length > 12) {
    errors.push('journal no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<ApacCargoJournal>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacCargoJournal>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacCargoJournal>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacCargoJournal>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<ApacCargoJournal>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacCargoJournal>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkLineCount(rec: Partial<ApacCargoJournal>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacCargoJournal>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkRatePct(rec: Partial<ApacCargoJournal>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkCreatedBy(rec: Partial<ApacCargoJournal>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateApacCargoJournal(rec: Partial<ApacCargoJournal>): string[] {
  const errors: string[] = [];
  checkJournalNo(rec, errors);
  checkCargoRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkLienFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkLineCount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkRatePct(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

