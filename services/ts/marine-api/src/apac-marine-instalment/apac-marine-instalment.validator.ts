// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-instalment - ahead of the audit cut-off

import { ApacMarineInstalment } from './apac-marine-instalment.model';

function checkInstalmentNo(rec: Partial<ApacMarineInstalment>, errors: string[]): void {
  const value = rec.instalmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('instalment no is required');
  } else if (value.length > 12) {
    errors.push('instalment no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineInstalment>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkRatePct(rec: Partial<ApacMarineInstalment>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacMarineInstalment>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkSumInsured(rec: Partial<ApacMarineInstalment>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacMarineInstalment>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<ApacMarineInstalment>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkQuantity(rec: Partial<ApacMarineInstalment>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacMarineInstalment>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateApacMarineInstalment(rec: Partial<ApacMarineInstalment>): string[] {
  const errors: string[] = [];
  checkInstalmentNo(rec, errors);
  checkMarineRef(rec, errors);
  checkRatePct(rec, errors);
  checkContactEmail(rec, errors);
  checkSumInsured(rec, errors);
  checkTreatyRef(rec, errors);
  checkVesselName(rec, errors);
  checkQuantity(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

