// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-exposure - so finance can reconcile

import { ApacLiabilityExposure } from './apac-liability-exposure.model';

function checkExposureNo(rec: Partial<ApacLiabilityExposure>, errors: string[]): void {
  const value = rec.exposureNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exposure no is required');
  } else if (value.length > 12) {
    errors.push('exposure no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityExposure>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<ApacLiabilityExposure>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkVesselName(rec: Partial<ApacLiabilityExposure>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacLiabilityExposure>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkContainerCount(rec: Partial<ApacLiabilityExposure>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacLiabilityExposure>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacLiabilityExposure>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<ApacLiabilityExposure>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkQuantity(rec: Partial<ApacLiabilityExposure>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkGrossAmount(rec: Partial<ApacLiabilityExposure>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

export function validateApacLiabilityExposure(rec: Partial<ApacLiabilityExposure>): string[] {
  const errors: string[] = [];
  checkExposureNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkRatePct(rec, errors);
  checkVesselName(rec, errors);
  checkCancelledFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkContactEmail(rec, errors);
  checkCreatedTs(rec, errors);
  checkStatusCode(rec, errors);
  checkQuantity(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

