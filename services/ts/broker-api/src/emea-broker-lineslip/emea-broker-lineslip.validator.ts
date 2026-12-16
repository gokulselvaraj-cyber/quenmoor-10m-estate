// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-lineslip - when the surveyor report arrives

import { EmeaBrokerLineslip } from './emea-broker-lineslip.model';

function checkLineslipNo(rec: Partial<EmeaBrokerLineslip>, errors: string[]): void {
  const value = rec.lineslipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('lineslip no is required');
  } else if (value.length > 12) {
    errors.push('lineslip no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerLineslip>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaBrokerLineslip>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaBrokerLineslip>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaBrokerLineslip>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaBrokerLineslip>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaBrokerLineslip>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaBrokerLineslip>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaBrokerLineslip>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<EmeaBrokerLineslip>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaBrokerLineslip>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaBrokerLineslip(rec: Partial<EmeaBrokerLineslip>): string[] {
  const errors: string[] = [];
  checkLineslipNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkInsuredName(rec, errors);
  checkStatusCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkReserveAmount(rec, errors);
  checkExpiryDate(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCreatedTs(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

