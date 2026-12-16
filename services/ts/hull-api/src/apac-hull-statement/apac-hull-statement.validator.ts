// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-statement - ahead of the audit cut-off

import { ApacHullStatement } from './apac-hull-statement.model';

function checkStatementNo(rec: Partial<ApacHullStatement>, errors: string[]): void {
  const value = rec.statementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('statement no is required');
  } else if (value.length > 12) {
    errors.push('statement no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullStatement>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacHullStatement>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<ApacHullStatement>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkContainerCount(rec: Partial<ApacHullStatement>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkLineCount(rec: Partial<ApacHullStatement>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacHullStatement>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<ApacHullStatement>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkVoyageRef(rec: Partial<ApacHullStatement>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacHullStatement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateApacHullStatement(rec: Partial<ApacHullStatement>): string[] {
  const errors: string[] = [];
  checkStatementNo(rec, errors);
  checkHullRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkQuantity(rec, errors);
  checkContainerCount(rec, errors);
  checkLineCount(rec, errors);
  checkSettlementDate(rec, errors);
  checkRatePct(rec, errors);
  checkVoyageRef(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

