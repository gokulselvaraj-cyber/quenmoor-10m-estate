// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-retrocession - when the surveyor report arrives

import { ApacFleetRetrocession } from './apac-fleet-retrocession.model';

function checkRetrocessionNo(rec: Partial<ApacFleetRetrocession>, errors: string[]): void {
  const value = rec.retrocessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('retrocession no is required');
  } else if (value.length > 12) {
    errors.push('retrocession no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetRetrocession>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacFleetRetrocession>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<ApacFleetRetrocession>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkSurveyorRef(rec: Partial<ApacFleetRetrocession>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCargoClass(rec: Partial<ApacFleetRetrocession>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkInsuredName(rec: Partial<ApacFleetRetrocession>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkNetAmount(rec: Partial<ApacFleetRetrocession>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkCountryCode(rec: Partial<ApacFleetRetrocession>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

export function validateApacFleetRetrocession(rec: Partial<ApacFleetRetrocession>): string[] {
  const errors: string[] = [];
  checkRetrocessionNo(rec, errors);
  checkFleetRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkCreatedBy(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCargoClass(rec, errors);
  checkInsuredName(rec, errors);
  checkNetAmount(rec, errors);
  checkCountryCode(rec, errors);
  return errors;
}

