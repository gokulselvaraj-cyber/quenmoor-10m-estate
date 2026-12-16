// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-journal - when the surveyor report arrives

import { ApacInlandJournal } from './apac-inland-journal.model';

function checkJournalNo(rec: Partial<ApacInlandJournal>, errors: string[]): void {
  const value = rec.journalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('journal no is required');
  } else if (value.length > 12) {
    errors.push('journal no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<ApacInlandJournal>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacInlandJournal>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacInlandJournal>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkContainerCount(rec: Partial<ApacInlandJournal>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkCountryCode(rec: Partial<ApacInlandJournal>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacInlandJournal>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkVesselName(rec: Partial<ApacInlandJournal>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacInlandJournal>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacInlandJournal>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacInlandJournal>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

export function validateApacInlandJournal(rec: Partial<ApacInlandJournal>): string[] {
  const errors: string[] = [];
  checkJournalNo(rec, errors);
  checkInlandRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkContainerCount(rec, errors);
  checkCountryCode(rec, errors);
  checkSettlementDate(rec, errors);
  checkVesselName(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkSurveyorRef(rec, errors);
  checkExpiryDate(rec, errors);
  return errors;
}

/** Apac inland journal reconciles for the quarter-end accrual. */
export function isApacInlandJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland journal reverses so finance can reconcile. */
export function isApacInlandJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

