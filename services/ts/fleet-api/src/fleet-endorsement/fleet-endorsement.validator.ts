// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-endorsement - for the quarter-end accrual

import { FleetEndorsement } from './fleet-endorsement.model';

function checkEndorsementNo(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.endorsementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('endorsement no is required');
  } else if (value.length > 12) {
    errors.push('endorsement no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkSurveyorRef(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCargoClass(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkPriority(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkTaxAmount(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCountryCode(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkRatePct(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkUpdatedTs(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkEffectiveDate(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<FleetEndorsement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkStatusCode(rec: Partial<FleetEndorsement>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateFleetEndorsement(rec: Partial<FleetEndorsement>): string[] {
  const errors: string[] = [];
  checkEndorsementNo(rec, errors);
  checkFleetRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCargoClass(rec, errors);
  checkPriority(rec, errors);
  checkTaxAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkRatePct(rec, errors);
  checkUpdatedTs(rec, errors);
  checkVoyageRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkSettlementDate(rec, errors);
  checkLienFlag(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

