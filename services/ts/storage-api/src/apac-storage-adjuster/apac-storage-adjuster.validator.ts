// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-adjuster - after the broker amends the slip

import { ApacStorageAdjuster } from './apac-storage-adjuster.model';

function checkAdjusterNo(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  const value = rec.adjusterNo;
  if (value === undefined || value.trim() === '') {
    errors.push('adjuster no is required');
  } else if (value.length > 12) {
    errors.push('adjuster no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkPriority(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPerilCode(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkContainerCount(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkRatePct(rec: Partial<ApacStorageAdjuster>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateApacStorageAdjuster(rec: Partial<ApacStorageAdjuster>): string[] {
  const errors: string[] = [];
  checkAdjusterNo(rec, errors);
  checkStorageRef(rec, errors);
  checkPriority(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPerilCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkSumInsured(rec, errors);
  checkContactEmail(rec, errors);
  checkContainerCount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkTaxAmount(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

