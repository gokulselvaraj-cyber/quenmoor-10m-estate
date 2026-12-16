// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-renewal - for the monthly bordereau

import { EmeaReinsuranceRenewal } from './emea-reinsurance-renewal.model';

function checkRenewalNo(rec: Partial<EmeaReinsuranceRenewal>, errors: string[]): void {
  const value = rec.renewalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('renewal no is required');
  } else if (value.length > 12) {
    errors.push('renewal no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceRenewal>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaReinsuranceRenewal>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaReinsuranceRenewal>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaReinsuranceRenewal>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkInsuredName(rec: Partial<EmeaReinsuranceRenewal>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaReinsuranceRenewal>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaReinsuranceRenewal>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaReinsuranceRenewal>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaReinsuranceRenewal>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateEmeaReinsuranceRenewal(rec: Partial<EmeaReinsuranceRenewal>): string[] {
  const errors: string[] = [];
  checkRenewalNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkApprovedFlag(rec, errors);
  checkInsuredName(rec, errors);
  checkSumInsured(rec, errors);
  checkSurveyorRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

function checkSettlementDate2(rec: Partial<EmeaReinsuranceRenewal>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkSettlementDate3(rec: Partial<EmeaReinsuranceRenewal>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

