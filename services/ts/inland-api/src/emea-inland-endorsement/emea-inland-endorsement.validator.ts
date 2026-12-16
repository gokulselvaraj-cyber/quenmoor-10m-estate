// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-endorsement - for the monthly bordereau

import { EmeaInlandEndorsement } from './emea-inland-endorsement.model';

function checkEndorsementNo(rec: Partial<EmeaInlandEndorsement>, errors: string[]): void {
  const value = rec.endorsementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('endorsement no is required');
  } else if (value.length > 12) {
    errors.push('endorsement no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandEndorsement>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaInlandEndorsement>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<EmeaInlandEndorsement>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<EmeaInlandEndorsement>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<EmeaInlandEndorsement>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaInlandEndorsement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCargoClass(rec: Partial<EmeaInlandEndorsement>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaInlandEndorsement>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaInlandEndorsement>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaInlandEndorsement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateEmeaInlandEndorsement(rec: Partial<EmeaInlandEndorsement>): string[] {
  const errors: string[] = [];
  checkEndorsementNo(rec, errors);
  checkInlandRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkCreatedTs(rec, errors);
  checkSettlementDate(rec, errors);
  checkVoyageRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkInsuredName(rec, errors);
  checkSumInsured(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

