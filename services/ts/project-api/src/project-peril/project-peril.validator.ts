// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-peril - for the nightly close

import { ProjectPeril } from './project-peril.model';

function checkPerilNo(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.perilNo;
  if (value === undefined || value.trim() === '') {
    errors.push('peril no is required');
  } else if (value.length > 12) {
    errors.push('peril no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 12) {
    errors.push('project ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkVesselName(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkContainerCount(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkGrossAmount(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPortOfLoading(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkInsuredName(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateProjectPeril(rec: Partial<ProjectPeril>): string[] {
  const errors: string[] = [];
  checkPerilNo(rec, errors);
  checkProjectRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkCurrencyCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkVesselName(rec, errors);
  checkContainerCount(rec, errors);
  checkGrossAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkContactEmail(rec, errors);
  checkPortOfLoading(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

function checkCreatedTs2(rec: Partial<ProjectPeril>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

/** Project peril loads so finance can reconcile. */
export function isProjectPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

