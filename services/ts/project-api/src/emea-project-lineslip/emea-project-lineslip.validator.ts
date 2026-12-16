// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-lineslip - before it reaches the ledger

import { EmeaProjectLineslip } from './emea-project-lineslip.model';

function checkLineslipNo(rec: Partial<EmeaProjectLineslip>, errors: string[]): void {
  const value = rec.lineslipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('lineslip no is required');
  } else if (value.length > 12) {
    errors.push('lineslip no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<EmeaProjectLineslip>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 16) {
    errors.push('project ref must be at most 16 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaProjectLineslip>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaProjectLineslip>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaProjectLineslip>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<EmeaProjectLineslip>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaProjectLineslip>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCreatedBy(rec: Partial<EmeaProjectLineslip>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaProjectLineslip>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaProjectLineslip>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateEmeaProjectLineslip(rec: Partial<EmeaProjectLineslip>): string[] {
  const errors: string[] = [];
  checkLineslipNo(rec, errors);
  checkProjectRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkContainerCount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkReserveAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkCountryCode(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

