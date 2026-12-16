// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-cancellation - after the broker amends the slip

import { EmeaLiabilityCancellation } from './emea-liability-cancellation.model';

function checkCancellationNo(rec: Partial<EmeaLiabilityCancellation>, errors: string[]): void {
  const value = rec.cancellationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cancellation no is required');
  } else if (value.length > 12) {
    errors.push('cancellation no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityCancellation>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityCancellation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkBrokerRef(rec: Partial<EmeaLiabilityCancellation>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaLiabilityCancellation>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaLiabilityCancellation>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityCancellation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCountryCode(rec: Partial<EmeaLiabilityCancellation>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaLiabilityCancellation>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaLiabilityCancellation>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<EmeaLiabilityCancellation>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<EmeaLiabilityCancellation>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateEmeaLiabilityCancellation(rec: Partial<EmeaLiabilityCancellation>): string[] {
  const errors: string[] = [];
  checkCancellationNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkLienFlag(rec, errors);
  checkBrokerRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkContainerCount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCountryCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkExpiryDate(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

