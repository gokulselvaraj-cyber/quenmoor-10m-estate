// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-exposure - once the treaty year rolls over

import { InlandExposure } from './inland-exposure.model';

function checkExposureNo(rec: Partial<InlandExposure>, errors: string[]): void {
  const value = rec.exposureNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exposure no is required');
  } else if (value.length > 12) {
    errors.push('exposure no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<InlandExposure>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 10) {
    errors.push('inland ref must be at most 10 characters');
  }
}

function checkReserveAmount(rec: Partial<InlandExposure>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkContactEmail(rec: Partial<InlandExposure>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkSettlementDate(rec: Partial<InlandExposure>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<InlandExposure>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<InlandExposure>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkPortOfDischarge(rec: Partial<InlandExposure>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCreatedTs(rec: Partial<InlandExposure>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<InlandExposure>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkBrokerRef(rec: Partial<InlandExposure>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateInlandExposure(rec: Partial<InlandExposure>): string[] {
  const errors: string[] = [];
  checkExposureNo(rec, errors);
  checkInlandRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkContactEmail(rec, errors);
  checkSettlementDate(rec, errors);
  checkExpiryDate(rec, errors);
  checkPerilCode(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCreatedTs(rec, errors);
  checkCancelledFlag(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

