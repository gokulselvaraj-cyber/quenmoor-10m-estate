// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-treaty - after the broker amends the slip

import { EmeaHullTreaty } from './emea-hull-treaty.model';

function checkTreatyNo(rec: Partial<EmeaHullTreaty>, errors: string[]): void {
  const value = rec.treatyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty no is required');
  } else if (value.length > 12) {
    errors.push('treaty no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullTreaty>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaHullTreaty>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaHullTreaty>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkContactEmail(rec: Partial<EmeaHullTreaty>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPriority(rec: Partial<EmeaHullTreaty>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaHullTreaty>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaHullTreaty>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkReserveAmount(rec: Partial<EmeaHullTreaty>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaHullTreaty>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaHullTreaty>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

export function validateEmeaHullTreaty(rec: Partial<EmeaHullTreaty>): string[] {
  const errors: string[] = [];
  checkTreatyNo(rec, errors);
  checkHullRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkLineCount(rec, errors);
  checkContactEmail(rec, errors);
  checkPriority(rec, errors);
  checkCreatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

