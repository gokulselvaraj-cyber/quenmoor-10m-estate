// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-ledger - when the surveyor report arrives

import { HullLedger } from './hull-ledger.model';

function checkLedgerNo(rec: Partial<HullLedger>, errors: string[]): void {
  const value = rec.ledgerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('ledger no is required');
  } else if (value.length > 12) {
    errors.push('ledger no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<HullLedger>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkRemarks(rec: Partial<HullLedger>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkSumInsured(rec: Partial<HullLedger>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkPortOfLoading(rec: Partial<HullLedger>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkNetAmount(rec: Partial<HullLedger>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<HullLedger>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLineCount(rec: Partial<HullLedger>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkPriority(rec: Partial<HullLedger>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkVoyageRef(rec: Partial<HullLedger>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateHullLedger(rec: Partial<HullLedger>): string[] {
  const errors: string[] = [];
  checkLedgerNo(rec, errors);
  checkHullRef(rec, errors);
  checkRemarks(rec, errors);
  checkSumInsured(rec, errors);
  checkPortOfLoading(rec, errors);
  checkNetAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLineCount(rec, errors);
  checkPriority(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

function checkSumInsured2(rec: Partial<HullLedger>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

