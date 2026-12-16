// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-referral - for sanction screening

import { EmeaHullReferral } from './emea-hull-referral.model';

function checkReferralNo(rec: Partial<EmeaHullReferral>, errors: string[]): void {
  const value = rec.referralNo;
  if (value === undefined || value.trim() === '') {
    errors.push('referral no is required');
  } else if (value.length > 12) {
    errors.push('referral no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullReferral>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaHullReferral>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaHullReferral>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkPriority(rec: Partial<EmeaHullReferral>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaHullReferral>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaHullReferral>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaHullReferral>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaHullReferral>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaHullReferral>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCreatedTs(rec: Partial<EmeaHullReferral>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

export function validateEmeaHullReferral(rec: Partial<EmeaHullReferral>): string[] {
  const errors: string[] = [];
  checkReferralNo(rec, errors);
  checkHullRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkGrossAmount(rec, errors);
  checkPriority(rec, errors);
  checkRemarks(rec, errors);
  checkContainerCount(rec, errors);
  checkCountryCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCreatedTs(rec, errors);
  return errors;
}

