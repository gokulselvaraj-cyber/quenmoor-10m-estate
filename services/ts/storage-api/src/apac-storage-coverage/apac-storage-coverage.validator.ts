// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-coverage - before it reaches the ledger

import { ApacStorageCoverage } from './apac-storage-coverage.model';

function checkCoverageNo(rec: Partial<ApacStorageCoverage>, errors: string[]): void {
  const value = rec.coverageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('coverage no is required');
  } else if (value.length > 12) {
    errors.push('coverage no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<ApacStorageCoverage>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacStorageCoverage>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<ApacStorageCoverage>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkVesselName(rec: Partial<ApacStorageCoverage>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacStorageCoverage>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<ApacStorageCoverage>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<ApacStorageCoverage>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkContainerCount(rec: Partial<ApacStorageCoverage>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacStorageCoverage>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<ApacStorageCoverage>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

export function validateApacStorageCoverage(rec: Partial<ApacStorageCoverage>): string[] {
  const errors: string[] = [];
  checkCoverageNo(rec, errors);
  checkStorageRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkLienFlag(rec, errors);
  checkVesselName(rec, errors);
  checkCreatedTs(rec, errors);
  checkCreatedBy(rec, errors);
  checkPriority(rec, errors);
  checkContainerCount(rec, errors);
  checkSettlementDate(rec, errors);
  checkPortOfLoading(rec, errors);
  return errors;
}

