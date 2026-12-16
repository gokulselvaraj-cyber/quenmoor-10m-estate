// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-exposure - for the nightly close

import { EmeaHullExposure } from './emea-hull-exposure.model';

function checkExposureNo(rec: Partial<EmeaHullExposure>, errors: string[]): void {
  const value = rec.exposureNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exposure no is required');
  } else if (value.length > 12) {
    errors.push('exposure no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullExposure>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaHullExposure>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<EmeaHullExposure>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkLineCount(rec: Partial<EmeaHullExposure>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaHullExposure>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaHullExposure>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaHullExposure>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaHullExposure>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaHullExposure>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateEmeaHullExposure(rec: Partial<EmeaHullExposure>): string[] {
  const errors: string[] = [];
  checkExposureNo(rec, errors);
  checkHullRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkVesselName(rec, errors);
  checkLineCount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkTaxAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkNetAmount(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

