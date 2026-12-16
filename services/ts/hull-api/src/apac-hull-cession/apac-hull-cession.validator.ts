// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-cession - for the monthly bordereau

import { ApacHullCession } from './apac-hull-cession.model';

function checkCessionNo(rec: Partial<ApacHullCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullCession>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacHullCession>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacHullCession>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<ApacHullCession>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkNetAmount(rec: Partial<ApacHullCession>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ApacHullCession>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacHullCession>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkPerilCode(rec: Partial<ApacHullCession>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCargoClass(rec: Partial<ApacHullCession>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacHullCession>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<ApacHullCession>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLineCount(rec: Partial<ApacHullCession>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

export function validateApacHullCession(rec: Partial<ApacHullCession>): string[] {
  const errors: string[] = [];
  checkCessionNo(rec, errors);
  checkHullRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkReserveAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkNetAmount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkPerilCode(rec, errors);
  checkCargoClass(rec, errors);
  checkSettlementDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLineCount(rec, errors);
  return errors;
}

