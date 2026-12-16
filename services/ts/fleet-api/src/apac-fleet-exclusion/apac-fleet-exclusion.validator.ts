// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-exclusion - so finance can reconcile

import { ApacFleetExclusion } from './apac-fleet-exclusion.model';

function checkExclusionNo(rec: Partial<ApacFleetExclusion>, errors: string[]): void {
  const value = rec.exclusionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exclusion no is required');
  } else if (value.length > 12) {
    errors.push('exclusion no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetExclusion>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkNetAmount(rec: Partial<ApacFleetExclusion>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacFleetExclusion>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacFleetExclusion>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacFleetExclusion>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfLoading(rec: Partial<ApacFleetExclusion>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacFleetExclusion>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkPriority(rec: Partial<ApacFleetExclusion>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkVesselName(rec: Partial<ApacFleetExclusion>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateApacFleetExclusion(rec: Partial<ApacFleetExclusion>): string[] {
  const errors: string[] = [];
  checkExclusionNo(rec, errors);
  checkFleetRef(rec, errors);
  checkNetAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfLoading(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkPriority(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

