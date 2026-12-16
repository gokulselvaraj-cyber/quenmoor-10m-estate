// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-bordereau - after the broker amends the slip

import { ApacLiabilityBordereau } from './apac-liability-bordereau.model';

function checkBordereauNo(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.bordereauNo;
  if (value === undefined || value.trim() === '') {
    errors.push('bordereau no is required');
  } else if (value.length > 12) {
    errors.push('bordereau no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkQuantity(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkTaxAmount(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkRemarks(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkPriority(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkSumInsured(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkPortOfLoading(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateApacLiabilityBordereau(rec: Partial<ApacLiabilityBordereau>): string[] {
  const errors: string[] = [];
  checkBordereauNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkLienFlag(rec, errors);
  checkQuantity(rec, errors);
  checkTaxAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkRemarks(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkPriority(rec, errors);
  checkSumInsured(rec, errors);
  checkPortOfLoading(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

function checkTaxAmount2(rec: Partial<ApacLiabilityBordereau>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

