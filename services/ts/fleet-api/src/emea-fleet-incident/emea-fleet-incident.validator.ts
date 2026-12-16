// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-incident - for sanction screening

import { EmeaFleetIncident } from './emea-fleet-incident.model';

function checkIncidentNo(rec: Partial<EmeaFleetIncident>, errors: string[]): void {
  const value = rec.incidentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('incident no is required');
  } else if (value.length > 12) {
    errors.push('incident no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetIncident>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaFleetIncident>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaFleetIncident>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaFleetIncident>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaFleetIncident>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaFleetIncident>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaFleetIncident>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<EmeaFleetIncident>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkNetAmount(rec: Partial<EmeaFleetIncident>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

export function validateEmeaFleetIncident(rec: Partial<EmeaFleetIncident>): string[] {
  const errors: string[] = [];
  checkIncidentNo(rec, errors);
  checkFleetRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkQuantity(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkInsuredName(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

