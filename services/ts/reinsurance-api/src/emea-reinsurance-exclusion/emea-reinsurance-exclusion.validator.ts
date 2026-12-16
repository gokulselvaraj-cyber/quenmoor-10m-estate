// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-exclusion - when the vessel changes flag

import { EmeaReinsuranceExclusion } from './emea-reinsurance-exclusion.model';

function checkExclusionNo(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  const value = rec.exclusionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exclusion no is required');
  } else if (value.length > 12) {
    errors.push('exclusion no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkReserveAmount(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkQuantity(rec: Partial<EmeaReinsuranceExclusion>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

export function validateEmeaReinsuranceExclusion(rec: Partial<EmeaReinsuranceExclusion>): string[] {
  const errors: string[] = [];
  checkExclusionNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkVesselName(rec, errors);
  checkCancelledFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkContactEmail(rec, errors);
  checkCountryCode(rec, errors);
  checkCargoClass(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

