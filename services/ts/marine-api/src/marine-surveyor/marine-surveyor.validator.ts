// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-surveyor - for the monthly bordereau

import { MarineSurveyor } from './marine-surveyor.model';

function checkSurveyorNo(rec: Partial<MarineSurveyor>, errors: string[]): void {
  const value = rec.surveyorNo;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor no is required');
  } else if (value.length > 12) {
    errors.push('surveyor no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<MarineSurveyor>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkCountryCode(rec: Partial<MarineSurveyor>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkEffectiveDate(rec: Partial<MarineSurveyor>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<MarineSurveyor>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCargoClass(rec: Partial<MarineSurveyor>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkVoyageRef(rec: Partial<MarineSurveyor>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<MarineSurveyor>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkSumInsured(rec: Partial<MarineSurveyor>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkSurveyorRef(rec: Partial<MarineSurveyor>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

export function validateMarineSurveyor(rec: Partial<MarineSurveyor>): string[] {
  const errors: string[] = [];
  checkSurveyorNo(rec, errors);
  checkMarineRef(rec, errors);
  checkCountryCode(rec, errors);
  checkEffectiveDate(rec, errors);
  checkStatusCode(rec, errors);
  checkCargoClass(rec, errors);
  checkVoyageRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkSumInsured(rec, errors);
  checkSurveyorRef(rec, errors);
  return errors;
}

