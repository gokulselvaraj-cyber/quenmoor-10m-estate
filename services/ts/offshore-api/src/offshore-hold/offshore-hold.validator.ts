// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-hold - when the vessel changes flag

import { OffshoreHold } from './offshore-hold.model';

function checkHoldNo(rec: Partial<OffshoreHold>, errors: string[]): void {
  const value = rec.holdNo;
  if (value === undefined || value.trim() === '') {
    errors.push('hold no is required');
  } else if (value.length > 12) {
    errors.push('hold no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreHold>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkGrossAmount(rec: Partial<OffshoreHold>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCountryCode(rec: Partial<OffshoreHold>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkLineCount(rec: Partial<OffshoreHold>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkVesselName(rec: Partial<OffshoreHold>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkVoyageRef(rec: Partial<OffshoreHold>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPortOfLoading(rec: Partial<OffshoreHold>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCreatedTs(rec: Partial<OffshoreHold>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<OffshoreHold>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<OffshoreHold>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateOffshoreHold(rec: Partial<OffshoreHold>): string[] {
  const errors: string[] = [];
  checkHoldNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkLineCount(rec, errors);
  checkVesselName(rec, errors);
  checkVoyageRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCreatedTs(rec, errors);
  checkTaxAmount(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

