// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-carrier - after the broker amends the slip

import { EmeaOffshoreCarrier } from './emea-offshore-carrier.model';

function checkCarrierNo(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  const value = rec.carrierNo;
  if (value === undefined || value.trim() === '') {
    errors.push('carrier no is required');
  } else if (value.length > 12) {
    errors.push('carrier no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkLineCount(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkRemarks(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaOffshoreCarrier(rec: Partial<EmeaOffshoreCarrier>): string[] {
  const errors: string[] = [];
  checkCarrierNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkLineCount(rec, errors);
  checkCreatedBy(rec, errors);
  checkUpdatedTs(rec, errors);
  checkBrokerRef(rec, errors);
  checkRemarks(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

function checkUpdatedTs2(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkLienFlag2(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkOffshoreRef2(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkCreatedBy2(rec: Partial<EmeaOffshoreCarrier>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

