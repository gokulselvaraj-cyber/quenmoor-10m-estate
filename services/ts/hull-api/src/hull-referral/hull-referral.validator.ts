// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-referral - once the treaty year rolls over

import { HullReferral } from './hull-referral.model';

function checkReferralNo(rec: Partial<HullReferral>, errors: string[]): void {
  const value = rec.referralNo;
  if (value === undefined || value.trim() === '') {
    errors.push('referral no is required');
  } else if (value.length > 12) {
    errors.push('referral no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<HullReferral>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkStatusCode(rec: Partial<HullReferral>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkBrokerRef(rec: Partial<HullReferral>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkSumInsured(rec: Partial<HullReferral>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkCargoClass(rec: Partial<HullReferral>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkGrossAmount(rec: Partial<HullReferral>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkReserveAmount(rec: Partial<HullReferral>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<HullReferral>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<HullReferral>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

export function validateHullReferral(rec: Partial<HullReferral>): string[] {
  const errors: string[] = [];
  checkReferralNo(rec, errors);
  checkHullRef(rec, errors);
  checkStatusCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkSumInsured(rec, errors);
  checkCargoClass(rec, errors);
  checkGrossAmount(rec, errors);
  checkReserveAmount(rec, errors);
  checkExpiryDate(rec, errors);
  checkCreatedTs(rec, errors);
  return errors;
}

