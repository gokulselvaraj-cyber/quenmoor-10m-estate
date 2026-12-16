// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-adjuster - so finance can reconcile

import { FleetAdjuster } from './fleet-adjuster.model';

function checkAdjusterNo(rec: Partial<FleetAdjuster>, errors: string[]): void {
  const value = rec.adjusterNo;
  if (value === undefined || value.trim() === '') {
    errors.push('adjuster no is required');
  } else if (value.length > 12) {
    errors.push('adjuster no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<FleetAdjuster>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkLienFlag(rec: Partial<FleetAdjuster>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkGrossAmount(rec: Partial<FleetAdjuster>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkReserveAmount(rec: Partial<FleetAdjuster>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<FleetAdjuster>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<FleetAdjuster>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCreatedTs(rec: Partial<FleetAdjuster>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<FleetAdjuster>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSurveyorRef(rec: Partial<FleetAdjuster>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<FleetAdjuster>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<FleetAdjuster>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateFleetAdjuster(rec: Partial<FleetAdjuster>): string[] {
  const errors: string[] = [];
  checkAdjusterNo(rec, errors);
  checkFleetRef(rec, errors);
  checkLienFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkReserveAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkContactEmail(rec, errors);
  checkCreatedTs(rec, errors);
  checkVoyageRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

