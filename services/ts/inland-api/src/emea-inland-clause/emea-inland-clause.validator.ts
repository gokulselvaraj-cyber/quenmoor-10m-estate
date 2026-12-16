// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-clause - for the nightly close

import { EmeaInlandClause } from './emea-inland-clause.model';

function checkClauseNo(rec: Partial<EmeaInlandClause>, errors: string[]): void {
  const value = rec.clauseNo;
  if (value === undefined || value.trim() === '') {
    errors.push('clause no is required');
  } else if (value.length > 12) {
    errors.push('clause no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandClause>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaInlandClause>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaInlandClause>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaInlandClause>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkVesselName(rec: Partial<EmeaInlandClause>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaInlandClause>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaInlandClause>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaInlandClause>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaInlandClause>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaInlandClause>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<EmeaInlandClause>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateEmeaInlandClause(rec: Partial<EmeaInlandClause>): string[] {
  const errors: string[] = [];
  checkClauseNo(rec, errors);
  checkInlandRef(rec, errors);
  checkCountryCode(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkSettlementDate(rec, errors);
  checkVesselName(rec, errors);
  checkPortOfLoading(rec, errors);
  checkTaxAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkStatusCode(rec, errors);
  checkExpiryDate(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

