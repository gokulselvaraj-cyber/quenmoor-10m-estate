// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-referral - for the monthly bordereau

import { ApacInlandReferral } from './apac-inland-referral.model';

function checkReferralNo(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.referralNo;
  if (value === undefined || value.trim() === '') {
    errors.push('referral no is required');
  } else if (value.length > 12) {
    errors.push('referral no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCreatedTs(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkTaxAmount(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkNetAmount(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateApacInlandReferral(rec: Partial<ApacInlandReferral>): string[] {
  const errors: string[] = [];
  checkReferralNo(rec, errors);
  checkInlandRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCreatedTs(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkVoyageRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkTaxAmount(rec, errors);
  checkCargoClass(rec, errors);
  checkNetAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkTreatyRef(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

function checkNetAmount2(rec: Partial<ApacInlandReferral>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

