// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-limit - for the quarter-end accrual

import { StorageLimit } from './storage-limit.model';

function checkLimitNo(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.limitNo;
  if (value === undefined || value.trim() === '') {
    errors.push('limit no is required');
  } else if (value.length > 12) {
    errors.push('limit no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkRatePct(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkContactEmail(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkApprovedFlag(rec: Partial<StorageLimit>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPerilCode(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkPortOfLoading(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkTreatyRef(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkVesselName(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkSurveyorRef(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<StorageLimit>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateStorageLimit(rec: Partial<StorageLimit>): string[] {
  const errors: string[] = [];
  checkLimitNo(rec, errors);
  checkStorageRef(rec, errors);
  checkSumInsured(rec, errors);
  checkRatePct(rec, errors);
  checkContactEmail(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPerilCode(rec, errors);
  checkPortOfLoading(rec, errors);
  checkTreatyRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkVesselName(rec, errors);
  checkSurveyorRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

