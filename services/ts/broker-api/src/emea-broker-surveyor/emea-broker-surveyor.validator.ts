// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-surveyor - when the vessel changes flag

import { EmeaBrokerSurveyor } from './emea-broker-surveyor.model';

function checkSurveyorNo(rec: Partial<EmeaBrokerSurveyor>, errors: string[]): void {
  const value = rec.surveyorNo;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor no is required');
  } else if (value.length > 12) {
    errors.push('surveyor no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerSurveyor>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaBrokerSurveyor>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaBrokerSurveyor>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPriority(rec: Partial<EmeaBrokerSurveyor>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerSurveyor>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCargoClass(rec: Partial<EmeaBrokerSurveyor>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkVesselName(rec: Partial<EmeaBrokerSurveyor>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaBrokerSurveyor>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaBrokerSurveyor>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaBrokerSurveyor>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaBrokerSurveyor>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateEmeaBrokerSurveyor(rec: Partial<EmeaBrokerSurveyor>): string[] {
  const errors: string[] = [];
  checkSurveyorNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPriority(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkVesselName(rec, errors);
  checkStatusCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkCountryCode(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

