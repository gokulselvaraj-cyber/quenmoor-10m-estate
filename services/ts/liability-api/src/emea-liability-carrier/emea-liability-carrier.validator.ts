// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-carrier - for the claims handler queue

import { EmeaLiabilityCarrier } from './emea-liability-carrier.model';

function checkCarrierNo(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.carrierNo;
  if (value === undefined || value.trim() === '') {
    errors.push('carrier no is required');
  } else if (value.length > 12) {
    errors.push('carrier no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkRatePct(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityCarrier>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaLiabilityCarrier(rec: Partial<EmeaLiabilityCarrier>): string[] {
  const errors: string[] = [];
  checkCarrierNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkRatePct(rec, errors);
  checkSumInsured(rec, errors);
  checkTaxAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkContainerCount(rec, errors);
  checkTreatyRef(rec, errors);
  checkInsuredName(rec, errors);
  checkPerilCode(rec, errors);
  checkCountryCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

