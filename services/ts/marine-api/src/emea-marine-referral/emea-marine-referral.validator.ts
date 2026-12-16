// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-referral - for the nightly close

import { EmeaMarineReferral } from './emea-marine-referral.model';

function checkReferralNo(rec: Partial<EmeaMarineReferral>, errors: string[]): void {
  const value = rec.referralNo;
  if (value === undefined || value.trim() === '') {
    errors.push('referral no is required');
  } else if (value.length > 12) {
    errors.push('referral no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineReferral>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 10) {
    errors.push('marine ref must be at most 10 characters');
  }
}

function checkQuantity(rec: Partial<EmeaMarineReferral>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaMarineReferral>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkVesselName(rec: Partial<EmeaMarineReferral>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaMarineReferral>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaMarineReferral>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaMarineReferral>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaMarineReferral>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCountryCode(rec: Partial<EmeaMarineReferral>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

export function validateEmeaMarineReferral(rec: Partial<EmeaMarineReferral>): string[] {
  const errors: string[] = [];
  checkReferralNo(rec, errors);
  checkMarineRef(rec, errors);
  checkQuantity(rec, errors);
  checkBrokerRef(rec, errors);
  checkVesselName(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkRemarks(rec, errors);
  checkInsuredName(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCountryCode(rec, errors);
  return errors;
}

