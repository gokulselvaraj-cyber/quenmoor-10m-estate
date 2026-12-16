// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-ledger - for the quarter-end accrual

import { ApacHullLedger } from './apac-hull-ledger.model';

function checkLedgerNo(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.ledgerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('ledger no is required');
  } else if (value.length > 12) {
    errors.push('ledger no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkSumInsured(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkLineCount(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkInsuredName(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCargoClass(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkQuantity(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkTaxAmount(rec: Partial<ApacHullLedger>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

export function validateApacHullLedger(rec: Partial<ApacHullLedger>): string[] {
  const errors: string[] = [];
  checkLedgerNo(rec, errors);
  checkHullRef(rec, errors);
  checkSumInsured(rec, errors);
  checkLineCount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkContactEmail(rec, errors);
  checkInsuredName(rec, errors);
  checkCargoClass(rec, errors);
  checkEffectiveDate(rec, errors);
  checkQuantity(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPortOfLoading(rec, errors);
  checkReserveAmount(rec, errors);
  checkTaxAmount(rec, errors);
  return errors;
}

