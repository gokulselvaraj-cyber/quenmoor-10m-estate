// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-slip - for the quarter-end accrual

import { ApacFleetSlip } from './apac-fleet-slip.model';

function checkSlipNo(rec: Partial<ApacFleetSlip>, errors: string[]): void {
  const value = rec.slipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('slip no is required');
  } else if (value.length > 12) {
    errors.push('slip no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetSlip>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkNetAmount(rec: Partial<ApacFleetSlip>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacFleetSlip>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacFleetSlip>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkCountryCode(rec: Partial<ApacFleetSlip>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkSurveyorRef(rec: Partial<ApacFleetSlip>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacFleetSlip>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkStatusCode(rec: Partial<ApacFleetSlip>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateApacFleetSlip(rec: Partial<ApacFleetSlip>): string[] {
  const errors: string[] = [];
  checkSlipNo(rec, errors);
  checkFleetRef(rec, errors);
  checkNetAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkTaxAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

