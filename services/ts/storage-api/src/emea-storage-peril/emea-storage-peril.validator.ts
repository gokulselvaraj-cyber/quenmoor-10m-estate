// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-peril - after the broker amends the slip

import { EmeaStoragePeril } from './emea-storage-peril.model';

function checkPerilNo(rec: Partial<EmeaStoragePeril>, errors: string[]): void {
  const value = rec.perilNo;
  if (value === undefined || value.trim() === '') {
    errors.push('peril no is required');
  } else if (value.length > 12) {
    errors.push('peril no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<EmeaStoragePeril>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 16) {
    errors.push('storage ref must be at most 16 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaStoragePeril>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaStoragePeril>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<EmeaStoragePeril>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaStoragePeril>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaStoragePeril>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<EmeaStoragePeril>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkStatusCode(rec: Partial<EmeaStoragePeril>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateEmeaStoragePeril(rec: Partial<EmeaStoragePeril>): string[] {
  const errors: string[] = [];
  checkPerilNo(rec, errors);
  checkStorageRef(rec, errors);
  checkSumInsured(rec, errors);
  checkCreatedTs(rec, errors);
  checkVesselName(rec, errors);
  checkSurveyorRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

