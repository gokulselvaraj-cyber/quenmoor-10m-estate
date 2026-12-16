// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-referral - for the quarter-end accrual

import { LiabilityReferral } from './liability-referral.model';

function checkReferralNo(rec: Partial<LiabilityReferral>, errors: string[]): void {
  const value = rec.referralNo;
  if (value === undefined || value.trim() === '') {
    errors.push('referral no is required');
  } else if (value.length > 12) {
    errors.push('referral no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityReferral>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkPerilCode(rec: Partial<LiabilityReferral>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkLienFlag(rec: Partial<LiabilityReferral>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<LiabilityReferral>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkSurveyorRef(rec: Partial<LiabilityReferral>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<LiabilityReferral>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkTreatyRef(rec: Partial<LiabilityReferral>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<LiabilityReferral>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkQuantity(rec: Partial<LiabilityReferral>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkPortOfLoading(rec: Partial<LiabilityReferral>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

export function validateLiabilityReferral(rec: Partial<LiabilityReferral>): string[] {
  const errors: string[] = [];
  checkReferralNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkPerilCode(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLineCount(rec, errors);
  checkTreatyRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkQuantity(rec, errors);
  checkPortOfLoading(rec, errors);
  return errors;
}

