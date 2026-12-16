// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-cession - before it reaches the ledger

import { EmeaReinsuranceCession } from './emea-reinsurance-cession.model';

function checkCessionNo(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkVesselName(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaReinsuranceCession>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

export function validateEmeaReinsuranceCession(rec: Partial<EmeaReinsuranceCession>): string[] {
  const errors: string[] = [];
  checkCessionNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkStatusCode(rec, errors);
  checkCurrencyCode(rec, errors);
  checkContactEmail(rec, errors);
  checkTreatyRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPerilCode(rec, errors);
  checkVesselName(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedTs(rec, errors);
  return errors;
}

