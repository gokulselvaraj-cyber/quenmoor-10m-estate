// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-peril - for the nightly close

import { EmeaHullPeril } from './emea-hull-peril.model';

function checkPerilNo(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.perilNo;
  if (value === undefined || value.trim() === '') {
    errors.push('peril no is required');
  } else if (value.length > 12) {
    errors.push('peril no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCurrencyCode(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPriority(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkVesselName(rec: Partial<EmeaHullPeril>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateEmeaHullPeril(rec: Partial<EmeaHullPeril>): string[] {
  const errors: string[] = [];
  checkPerilNo(rec, errors);
  checkHullRef(rec, errors);
  checkStatusCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkRatePct(rec, errors);
  checkSettlementDate(rec, errors);
  checkPerilCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCurrencyCode(rec, errors);
  checkContactEmail(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPriority(rec, errors);
  checkInsuredName(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

