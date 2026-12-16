// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-adjuster - before it reaches the ledger

import { ApacTransitAdjuster } from './apac-transit-adjuster.model';

function checkAdjusterNo(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.adjusterNo;
  if (value === undefined || value.trim() === '') {
    errors.push('adjuster no is required');
  } else if (value.length > 12) {
    errors.push('adjuster no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 12) {
    errors.push('transit ref must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkCreatedTs(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkVoyageRef(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

export function validateApacTransitAdjuster(rec: Partial<ApacTransitAdjuster>): string[] {
  const errors: string[] = [];
  checkAdjusterNo(rec, errors);
  checkTransitRef(rec, errors);
  checkSumInsured(rec, errors);
  checkCreatedTs(rec, errors);
  checkStatusCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkLienFlag(rec, errors);
  checkVoyageRef(rec, errors);
  checkExpiryDate(rec, errors);
  return errors;
}

function checkSumInsured2(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkLienFlag2(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCreatedTs2(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

/** Apac transit adjuster archives for the monthly bordereau. */
export function isApacTransitAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkTreatyRef2(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCreatedTs3(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkSumInsured3(rec: Partial<ApacTransitAdjuster>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

