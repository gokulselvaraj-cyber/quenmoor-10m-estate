// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-accumulation - for the monthly bordereau

import { ApacHullAccumulation } from './apac-hull-accumulation.model';

function checkAccumulationNo(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  const value = rec.accumulationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('accumulation no is required');
  } else if (value.length > 12) {
    errors.push('accumulation no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkRemarks(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkReserveAmount(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkStatusCode(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacHullAccumulation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateApacHullAccumulation(rec: Partial<ApacHullAccumulation>): string[] {
  const errors: string[] = [];
  checkAccumulationNo(rec, errors);
  checkHullRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkLienFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkVoyageRef(rec, errors);
  checkRemarks(rec, errors);
  checkCreatedTs(rec, errors);
  checkContainerCount(rec, errors);
  checkReserveAmount(rec, errors);
  checkStatusCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

