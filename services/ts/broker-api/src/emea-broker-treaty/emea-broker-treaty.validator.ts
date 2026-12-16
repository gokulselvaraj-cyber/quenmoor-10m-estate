// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-treaty - when the vessel changes flag

import { EmeaBrokerTreaty } from './emea-broker-treaty.model';

function checkTreatyNo(rec: Partial<EmeaBrokerTreaty>, errors: string[]): void {
  const value = rec.treatyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty no is required');
  } else if (value.length > 12) {
    errors.push('treaty no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerTreaty>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaBrokerTreaty>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkTaxAmount(rec: Partial<EmeaBrokerTreaty>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaBrokerTreaty>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<EmeaBrokerTreaty>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkRemarks(rec: Partial<EmeaBrokerTreaty>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaBrokerTreaty>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerTreaty>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<EmeaBrokerTreaty>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaBrokerTreaty>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

export function validateEmeaBrokerTreaty(rec: Partial<EmeaBrokerTreaty>): string[] {
  const errors: string[] = [];
  checkTreatyNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkLienFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkVesselName(rec, errors);
  checkRemarks(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCountryCode(rec, errors);
  return errors;
}

