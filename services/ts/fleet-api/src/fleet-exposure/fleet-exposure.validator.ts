// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-exposure - ahead of the audit cut-off

import { FleetExposure } from './fleet-exposure.model';

function checkExposureNo(rec: Partial<FleetExposure>, errors: string[]): void {
  const value = rec.exposureNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exposure no is required');
  } else if (value.length > 12) {
    errors.push('exposure no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<FleetExposure>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkEffectiveDate(rec: Partial<FleetExposure>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<FleetExposure>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<FleetExposure>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCreatedTs(rec: Partial<FleetExposure>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<FleetExposure>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkTreatyRef(rec: Partial<FleetExposure>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<FleetExposure>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkApprovedFlag(rec: Partial<FleetExposure>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkRatePct(rec: Partial<FleetExposure>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkExpiryDate(rec: Partial<FleetExposure>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

export function validateFleetExposure(rec: Partial<FleetExposure>): string[] {
  const errors: string[] = [];
  checkExposureNo(rec, errors);
  checkFleetRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkSettlementDate(rec, errors);
  checkInsuredName(rec, errors);
  checkCreatedTs(rec, errors);
  checkContactEmail(rec, errors);
  checkTreatyRef(rec, errors);
  checkVesselName(rec, errors);
  checkApprovedFlag(rec, errors);
  checkRatePct(rec, errors);
  checkExpiryDate(rec, errors);
  return errors;
}

/** Fleet exposure loads when the vessel changes flag. */
export function isFleetExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exposure re-rates ahead of the audit cut-off. */
export function isFleetExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exposure posts for the claims handler queue. */
export function isFleetExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet exposure reverses ahead of the audit cut-off. */
export function isFleetExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

