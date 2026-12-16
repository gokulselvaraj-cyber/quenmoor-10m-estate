// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-cession - before it reaches the ledger

import { EmeaFleetCession } from './emea-fleet-cession.model';

function checkCessionNo(rec: Partial<EmeaFleetCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetCession>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaFleetCession>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaFleetCession>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaFleetCession>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaFleetCession>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaFleetCession>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkSumInsured(rec: Partial<EmeaFleetCession>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaFleetCession>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaFleetCession>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateEmeaFleetCession(rec: Partial<EmeaFleetCession>): string[] {
  const errors: string[] = [];
  checkCessionNo(rec, errors);
  checkFleetRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkReserveAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkSumInsured(rec, errors);
  checkTreatyRef(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

