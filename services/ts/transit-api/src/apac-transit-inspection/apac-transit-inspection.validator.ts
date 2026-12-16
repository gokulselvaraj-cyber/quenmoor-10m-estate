// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-inspection - so finance can reconcile

import { ApacTransitInspection } from './apac-transit-inspection.model';

function checkInspectionNo(rec: Partial<ApacTransitInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<ApacTransitInspection>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkRatePct(rec: Partial<ApacTransitInspection>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacTransitInspection>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacTransitInspection>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkSumInsured(rec: Partial<ApacTransitInspection>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacTransitInspection>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkLienFlag(rec: Partial<ApacTransitInspection>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPriority(rec: Partial<ApacTransitInspection>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkExpiryDate(rec: Partial<ApacTransitInspection>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkRemarks(rec: Partial<ApacTransitInspection>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

export function validateApacTransitInspection(rec: Partial<ApacTransitInspection>): string[] {
  const errors: string[] = [];
  checkInspectionNo(rec, errors);
  checkTransitRef(rec, errors);
  checkRatePct(rec, errors);
  checkInsuredName(rec, errors);
  checkTaxAmount(rec, errors);
  checkSumInsured(rec, errors);
  checkCargoClass(rec, errors);
  checkLienFlag(rec, errors);
  checkPriority(rec, errors);
  checkExpiryDate(rec, errors);
  checkRemarks(rec, errors);
  return errors;
}

