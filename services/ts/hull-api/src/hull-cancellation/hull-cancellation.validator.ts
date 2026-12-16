// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-cancellation - after the broker amends the slip

import { HullCancellation } from './hull-cancellation.model';

function checkCancellationNo(rec: Partial<HullCancellation>, errors: string[]): void {
  const value = rec.cancellationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cancellation no is required');
  } else if (value.length > 12) {
    errors.push('cancellation no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<HullCancellation>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkContactEmail(rec: Partial<HullCancellation>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkSettlementDate(rec: Partial<HullCancellation>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<HullCancellation>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkLienFlag(rec: Partial<HullCancellation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSurveyorRef(rec: Partial<HullCancellation>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<HullCancellation>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkTaxAmount(rec: Partial<HullCancellation>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<HullCancellation>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<HullCancellation>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<HullCancellation>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkApprovedFlag(rec: Partial<HullCancellation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkRatePct(rec: Partial<HullCancellation>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateHullCancellation(rec: Partial<HullCancellation>): string[] {
  const errors: string[] = [];
  checkCancellationNo(rec, errors);
  checkHullRef(rec, errors);
  checkContactEmail(rec, errors);
  checkSettlementDate(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkLienFlag(rec, errors);
  checkSurveyorRef(rec, errors);
  checkPriority(rec, errors);
  checkTaxAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkTreatyRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkApprovedFlag(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

