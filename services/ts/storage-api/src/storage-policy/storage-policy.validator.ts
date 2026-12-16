// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-policy - for the quarter-end accrual

import { StoragePolicy } from './storage-policy.model';

function checkPolicyNo(rec: Partial<StoragePolicy>, errors: string[]): void {
  const value = rec.policyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('policy no is required');
  } else if (value.length > 12) {
    errors.push('policy no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StoragePolicy>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 16) {
    errors.push('storage ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<StoragePolicy>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkVesselName(rec: Partial<StoragePolicy>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkStatusCode(rec: Partial<StoragePolicy>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkApprovedFlag(rec: Partial<StoragePolicy>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkContactEmail(rec: Partial<StoragePolicy>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkLienFlag(rec: Partial<StoragePolicy>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkInsuredName(rec: Partial<StoragePolicy>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateStoragePolicy(rec: Partial<StoragePolicy>): string[] {
  const errors: string[] = [];
  checkPolicyNo(rec, errors);
  checkStorageRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkVesselName(rec, errors);
  checkStatusCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkLienFlag(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

