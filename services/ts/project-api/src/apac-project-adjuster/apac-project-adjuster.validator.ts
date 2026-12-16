// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-adjuster - for the quarter-end accrual

import { ApacProjectAdjuster } from './apac-project-adjuster.model';

function checkAdjusterNo(rec: Partial<ApacProjectAdjuster>, errors: string[]): void {
  const value = rec.adjusterNo;
  if (value === undefined || value.trim() === '') {
    errors.push('adjuster no is required');
  } else if (value.length > 12) {
    errors.push('adjuster no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ApacProjectAdjuster>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 10) {
    errors.push('project ref must be at most 10 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacProjectAdjuster>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<ApacProjectAdjuster>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<ApacProjectAdjuster>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCargoClass(rec: Partial<ApacProjectAdjuster>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacProjectAdjuster>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacProjectAdjuster>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkVesselName(rec: Partial<ApacProjectAdjuster>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacProjectAdjuster>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkInsuredName(rec: Partial<ApacProjectAdjuster>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkPerilCode(rec: Partial<ApacProjectAdjuster>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateApacProjectAdjuster(rec: Partial<ApacProjectAdjuster>): string[] {
  const errors: string[] = [];
  checkAdjusterNo(rec, errors);
  checkProjectRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCreatedBy(rec, errors);
  checkLienFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkBrokerRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkVesselName(rec, errors);
  checkApprovedFlag(rec, errors);
  checkInsuredName(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

