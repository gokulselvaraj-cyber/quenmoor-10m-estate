// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-currency - after the broker amends the slip

import { EmeaFleetCurrency } from './emea-fleet-currency.model';

function checkCurrencyNo(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 12) {
    errors.push('fleet ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkReserveAmount(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPriority(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkQuantity(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaFleetCurrency>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateEmeaFleetCurrency(rec: Partial<EmeaFleetCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkFleetRef(rec, errors);
  checkLienFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkStatusCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkContactEmail(rec, errors);
  checkPriority(rec, errors);
  checkCancelledFlag(rec, errors);
  checkQuantity(rec, errors);
  checkVoyageRef(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

