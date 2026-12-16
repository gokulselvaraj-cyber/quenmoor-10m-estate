// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-commission - for sanction screening

import { EmeaReinsuranceCommission } from './emea-reinsurance-commission.model';

function checkCommissionNo(rec: Partial<EmeaReinsuranceCommission>, errors: string[]): void {
  const value = rec.commissionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('commission no is required');
  } else if (value.length > 12) {
    errors.push('commission no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceCommission>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 10) {
    errors.push('reinsurance ref must be at most 10 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaReinsuranceCommission>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaReinsuranceCommission>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<EmeaReinsuranceCommission>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaReinsuranceCommission>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaReinsuranceCommission>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaReinsuranceCommission>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkPriority(rec: Partial<EmeaReinsuranceCommission>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaReinsuranceCommission>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaReinsuranceCommission>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

export function validateEmeaReinsuranceCommission(rec: Partial<EmeaReinsuranceCommission>): string[] {
  const errors: string[] = [];
  checkCommissionNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkQuantity(rec, errors);
  checkSurveyorRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkPriority(rec, errors);
  checkSumInsured(rec, errors);
  checkPortOfLoading(rec, errors);
  return errors;
}

