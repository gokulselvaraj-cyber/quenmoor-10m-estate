// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-container - for sanction screening

import { EmeaReinsuranceContainer } from './emea-reinsurance-container.model';

function checkContainerNo(rec: Partial<EmeaReinsuranceContainer>, errors: string[]): void {
  const value = rec.containerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('container no is required');
  } else if (value.length > 12) {
    errors.push('container no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceContainer>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaReinsuranceContainer>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<EmeaReinsuranceContainer>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaReinsuranceContainer>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaReinsuranceContainer>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaReinsuranceContainer>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<EmeaReinsuranceContainer>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaReinsuranceContainer>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<EmeaReinsuranceContainer>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaReinsuranceContainer>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaReinsuranceContainer>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateEmeaReinsuranceContainer(rec: Partial<EmeaReinsuranceContainer>): string[] {
  const errors: string[] = [];
  checkContainerNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkCountryCode(rec, errors);
  checkExpiryDate(rec, errors);
  checkRatePct(rec, errors);
  checkSurveyorRef(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

