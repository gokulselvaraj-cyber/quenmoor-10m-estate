// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-port - ahead of the audit cut-off

import { EmeaOffshorePort } from './emea-offshore-port.model';

function checkPortNo(rec: Partial<EmeaOffshorePort>, errors: string[]): void {
  const value = rec.portNo;
  if (value === undefined || value.trim() === '') {
    errors.push('port no is required');
  } else if (value.length > 12) {
    errors.push('port no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshorePort>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaOffshorePort>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCreatedTs(rec: Partial<EmeaOffshorePort>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkTreatyRef(rec: Partial<EmeaOffshorePort>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaOffshorePort>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaOffshorePort>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<EmeaOffshorePort>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaOffshorePort>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

export function validateEmeaOffshorePort(rec: Partial<EmeaOffshorePort>): string[] {
  const errors: string[] = [];
  checkPortNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCreatedTs(rec, errors);
  checkTreatyRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCountryCode(rec, errors);
  checkContainerCount(rec, errors);
  return errors;
}

