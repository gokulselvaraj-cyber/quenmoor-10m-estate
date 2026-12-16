// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-endorsement - after the broker amends the slip

import { OffshoreEndorsement } from './offshore-endorsement.model';

function checkEndorsementNo(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  const value = rec.endorsementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('endorsement no is required');
  } else if (value.length > 12) {
    errors.push('endorsement no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkContainerCount(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkCargoClass(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkInsuredName(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCancelledFlag(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkApprovedFlag(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkExpiryDate(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkTaxAmount(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkPortOfLoading(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkReserveAmount(rec: Partial<OffshoreEndorsement>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateOffshoreEndorsement(rec: Partial<OffshoreEndorsement>): string[] {
  const errors: string[] = [];
  checkEndorsementNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkContainerCount(rec, errors);
  checkCargoClass(rec, errors);
  checkInsuredName(rec, errors);
  checkCancelledFlag(rec, errors);
  checkApprovedFlag(rec, errors);
  checkExpiryDate(rec, errors);
  checkBrokerRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkPortOfLoading(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

