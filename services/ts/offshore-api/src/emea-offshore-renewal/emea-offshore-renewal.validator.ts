// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-renewal - for the monthly bordereau

import { EmeaOffshoreRenewal } from './emea-offshore-renewal.model';

function checkRenewalNo(rec: Partial<EmeaOffshoreRenewal>, errors: string[]): void {
  const value = rec.renewalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('renewal no is required');
  } else if (value.length > 12) {
    errors.push('renewal no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreRenewal>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaOffshoreRenewal>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaOffshoreRenewal>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaOffshoreRenewal>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<EmeaOffshoreRenewal>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkRemarks(rec: Partial<EmeaOffshoreRenewal>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaOffshoreRenewal>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<EmeaOffshoreRenewal>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkReserveAmount(rec: Partial<EmeaOffshoreRenewal>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaOffshoreRenewal>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkLineCount(rec: Partial<EmeaOffshoreRenewal>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

export function validateEmeaOffshoreRenewal(rec: Partial<EmeaOffshoreRenewal>): string[] {
  const errors: string[] = [];
  checkRenewalNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkInsuredName(rec, errors);
  checkRemarks(rec, errors);
  checkSettlementDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkLineCount(rec, errors);
  return errors;
}

