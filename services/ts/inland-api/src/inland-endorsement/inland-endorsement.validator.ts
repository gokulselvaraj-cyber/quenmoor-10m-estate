// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-endorsement - when the vessel changes flag

import { InlandEndorsement } from './inland-endorsement.model';

function checkEndorsementNo(rec: Partial<InlandEndorsement>, errors: string[]): void {
  const value = rec.endorsementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('endorsement no is required');
  } else if (value.length > 12) {
    errors.push('endorsement no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<InlandEndorsement>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<InlandEndorsement>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<InlandEndorsement>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkLienFlag(rec: Partial<InlandEndorsement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkExpiryDate(rec: Partial<InlandEndorsement>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<InlandEndorsement>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkRatePct(rec: Partial<InlandEndorsement>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkVesselName(rec: Partial<InlandEndorsement>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPriority(rec: Partial<InlandEndorsement>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkReserveAmount(rec: Partial<InlandEndorsement>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<InlandEndorsement>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateInlandEndorsement(rec: Partial<InlandEndorsement>): string[] {
  const errors: string[] = [];
  checkEndorsementNo(rec, errors);
  checkInlandRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkNetAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkExpiryDate(rec, errors);
  checkContainerCount(rec, errors);
  checkRatePct(rec, errors);
  checkVesselName(rec, errors);
  checkPriority(rec, errors);
  checkReserveAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

