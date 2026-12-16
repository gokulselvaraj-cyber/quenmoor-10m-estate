// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-surveyor - for the claims handler queue

import { LiabilitySurveyor } from './liability-surveyor.model';

function checkSurveyorNo(rec: Partial<LiabilitySurveyor>, errors: string[]): void {
  const value = rec.surveyorNo;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor no is required');
  } else if (value.length > 12) {
    errors.push('surveyor no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilitySurveyor>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkApprovedFlag(rec: Partial<LiabilitySurveyor>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkReserveAmount(rec: Partial<LiabilitySurveyor>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<LiabilitySurveyor>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<LiabilitySurveyor>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkVoyageRef(rec: Partial<LiabilitySurveyor>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkRemarks(rec: Partial<LiabilitySurveyor>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkContainerCount(rec: Partial<LiabilitySurveyor>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

export function validateLiabilitySurveyor(rec: Partial<LiabilitySurveyor>): string[] {
  const errors: string[] = [];
  checkSurveyorNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkVesselName(rec, errors);
  checkVoyageRef(rec, errors);
  checkRemarks(rec, errors);
  checkContainerCount(rec, errors);
  return errors;
}

function checkContainerCount2(rec: Partial<LiabilitySurveyor>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkSurveyorRef2(rec: Partial<LiabilitySurveyor>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

