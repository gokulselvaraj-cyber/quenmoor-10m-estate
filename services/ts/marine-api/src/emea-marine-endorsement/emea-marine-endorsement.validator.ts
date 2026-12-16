// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-endorsement - for sanction screening

import { EmeaMarineEndorsement } from './emea-marine-endorsement.model';

function checkEndorsementNo(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  const value = rec.endorsementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('endorsement no is required');
  } else if (value.length > 12) {
    errors.push('endorsement no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSurveyorRef(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkQuantity(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkRemarks(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaMarineEndorsement>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateEmeaMarineEndorsement(rec: Partial<EmeaMarineEndorsement>): string[] {
  const errors: string[] = [];
  checkEndorsementNo(rec, errors);
  checkMarineRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkLienFlag(rec, errors);
  checkSurveyorRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkQuantity(rec, errors);
  checkGrossAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkRemarks(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

