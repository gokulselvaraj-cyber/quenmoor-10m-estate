// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-surveyor - for the quarter-end accrual

import { EmeaFleetSurveyor } from './emea-fleet-surveyor.model';

function checkSurveyorNo(rec: Partial<EmeaFleetSurveyor>, errors: string[]): void {
  const value = rec.surveyorNo;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor no is required');
  } else if (value.length > 12) {
    errors.push('surveyor no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetSurveyor>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaFleetSurveyor>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaFleetSurveyor>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaFleetSurveyor>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaFleetSurveyor>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkQuantity(rec: Partial<EmeaFleetSurveyor>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaFleetSurveyor>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaFleetSurveyor>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaFleetSurveyor(rec: Partial<EmeaFleetSurveyor>): string[] {
  const errors: string[] = [];
  checkSurveyorNo(rec, errors);
  checkFleetRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkContainerCount(rec, errors);
  checkNetAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkQuantity(rec, errors);
  checkLineCount(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

