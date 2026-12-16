// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-exclusion - after the broker amends the slip

import { ApacBrokerExclusion } from './apac-broker-exclusion.model';

function checkExclusionNo(rec: Partial<ApacBrokerExclusion>, errors: string[]): void {
  const value = rec.exclusionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exclusion no is required');
  } else if (value.length > 12) {
    errors.push('exclusion no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerExclusion>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacBrokerExclusion>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkContactEmail(rec: Partial<ApacBrokerExclusion>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkInsuredName(rec: Partial<ApacBrokerExclusion>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacBrokerExclusion>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<ApacBrokerExclusion>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacBrokerExclusion>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkContainerCount(rec: Partial<ApacBrokerExclusion>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacBrokerExclusion>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateApacBrokerExclusion(rec: Partial<ApacBrokerExclusion>): string[] {
  const errors: string[] = [];
  checkExclusionNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkInsuredName(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPerilCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkContainerCount(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

