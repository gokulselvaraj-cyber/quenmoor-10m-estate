// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-incident - for the quarter-end accrual

import { ApacFleetIncident } from './apac-fleet-incident.model';

function checkIncidentNo(rec: Partial<ApacFleetIncident>, errors: string[]): void {
  const value = rec.incidentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('incident no is required');
  } else if (value.length > 12) {
    errors.push('incident no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetIncident>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<ApacFleetIncident>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkSumInsured(rec: Partial<ApacFleetIncident>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkTaxAmount(rec: Partial<ApacFleetIncident>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacFleetIncident>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkStatusCode(rec: Partial<ApacFleetIncident>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacFleetIncident>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacFleetIncident>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkSettlementDate(rec: Partial<ApacFleetIncident>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateApacFleetIncident(rec: Partial<ApacFleetIncident>): string[] {
  const errors: string[] = [];
  checkIncidentNo(rec, errors);
  checkFleetRef(rec, errors);
  checkInsuredName(rec, errors);
  checkSumInsured(rec, errors);
  checkTaxAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkStatusCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

