// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-statement - when the vessel changes flag

import { FleetStatement } from './fleet-statement.model';

function checkStatementNo(rec: Partial<FleetStatement>, errors: string[]): void {
  const value = rec.statementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('statement no is required');
  } else if (value.length > 12) {
    errors.push('statement no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<FleetStatement>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkSurveyorRef(rec: Partial<FleetStatement>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<FleetStatement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCreatedTs(rec: Partial<FleetStatement>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<FleetStatement>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkRatePct(rec: Partial<FleetStatement>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkContactEmail(rec: Partial<FleetStatement>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPortOfDischarge(rec: Partial<FleetStatement>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCreatedBy(rec: Partial<FleetStatement>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateFleetStatement(rec: Partial<FleetStatement>): string[] {
  const errors: string[] = [];
  checkStatementNo(rec, errors);
  checkFleetRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCreatedTs(rec, errors);
  checkContainerCount(rec, errors);
  checkRatePct(rec, errors);
  checkContactEmail(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

function checkFleetRef2(rec: Partial<FleetStatement>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

