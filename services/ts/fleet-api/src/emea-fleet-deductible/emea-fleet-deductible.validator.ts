// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-deductible - for the claims handler queue

import { EmeaFleetDeductible } from './emea-fleet-deductible.model';

function checkDeductibleNo(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCreatedBy(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaFleetDeductible>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

export function validateEmeaFleetDeductible(rec: Partial<EmeaFleetDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkFleetRef(rec, errors);
  checkStatusCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkCountryCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkContainerCount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkSumInsured(rec, errors);
  checkSurveyorRef(rec, errors);
  return errors;
}

