// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-cession - for the monthly bordereau

import { ApacReinsuranceCession } from './apac-reinsurance-cession.model';

function checkCessionNo(rec: Partial<ApacReinsuranceCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceCession>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<ApacReinsuranceCession>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacReinsuranceCession>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacReinsuranceCession>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPriority(rec: Partial<ApacReinsuranceCession>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkQuantity(rec: Partial<ApacReinsuranceCession>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkVoyageRef(rec: Partial<ApacReinsuranceCession>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkRatePct(rec: Partial<ApacReinsuranceCession>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateApacReinsuranceCession(rec: Partial<ApacReinsuranceCession>): string[] {
  const errors: string[] = [];
  checkCessionNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkStatusCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPriority(rec, errors);
  checkQuantity(rec, errors);
  checkVoyageRef(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

function checkQuantity2(rec: Partial<ApacReinsuranceCession>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

