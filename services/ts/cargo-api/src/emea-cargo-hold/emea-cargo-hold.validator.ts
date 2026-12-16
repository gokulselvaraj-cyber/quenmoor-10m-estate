// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-hold - after the broker amends the slip

import { EmeaCargoHold } from './emea-cargo-hold.model';

function checkHoldNo(rec: Partial<EmeaCargoHold>, errors: string[]): void {
  const value = rec.holdNo;
  if (value === undefined || value.trim() === '') {
    errors.push('hold no is required');
  } else if (value.length > 12) {
    errors.push('hold no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoHold>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaCargoHold>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaCargoHold>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaCargoHold>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<EmeaCargoHold>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaCargoHold>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCurrencyCode(rec: Partial<EmeaCargoHold>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaCargoHold>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaCargoHold>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaCargoHold>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPortOfLoading(rec: Partial<EmeaCargoHold>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

export function validateEmeaCargoHold(rec: Partial<EmeaCargoHold>): string[] {
  const errors: string[] = [];
  checkHoldNo(rec, errors);
  checkCargoRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkContactEmail(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCargoClass(rec, errors);
  checkLienFlag(rec, errors);
  checkCurrencyCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPortOfLoading(rec, errors);
  return errors;
}

