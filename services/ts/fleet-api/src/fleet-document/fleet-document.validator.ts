// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-document - once the treaty year rolls over

import { FleetDocument } from './fleet-document.model';

function checkDocumentNo(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.documentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('document no is required');
  } else if (value.length > 12) {
    errors.push('document no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkLineCount(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkSurveyorRef(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPortOfDischarge(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCreatedTs(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCountryCode(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkSettlementDate(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateFleetDocument(rec: Partial<FleetDocument>): string[] {
  const errors: string[] = [];
  checkDocumentNo(rec, errors);
  checkFleetRef(rec, errors);
  checkLineCount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkVesselName(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCreatedTs(rec, errors);
  checkCreatedBy(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCountryCode(rec, errors);
  checkSettlementDate(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

function checkCreatedTs2(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkVesselName2(rec: Partial<FleetDocument>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

