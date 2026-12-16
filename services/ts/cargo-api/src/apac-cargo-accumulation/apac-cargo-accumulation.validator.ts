// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-accumulation - so finance can reconcile

import { ApacCargoAccumulation } from './apac-cargo-accumulation.model';

function checkAccumulationNo(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.accumulationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('accumulation no is required');
  } else if (value.length > 12) {
    errors.push('accumulation no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkContactEmail(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkRemarks(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCountryCode(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkRatePct(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkSumInsured(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkVoyageRef(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<ApacCargoAccumulation>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateApacCargoAccumulation(rec: Partial<ApacCargoAccumulation>): string[] {
  const errors: string[] = [];
  checkAccumulationNo(rec, errors);
  checkCargoRef(rec, errors);
  checkContactEmail(rec, errors);
  checkRemarks(rec, errors);
  checkCreatedTs(rec, errors);
  checkVesselName(rec, errors);
  checkCountryCode(rec, errors);
  checkRatePct(rec, errors);
  checkSumInsured(rec, errors);
  checkVoyageRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkExpiryDate(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

