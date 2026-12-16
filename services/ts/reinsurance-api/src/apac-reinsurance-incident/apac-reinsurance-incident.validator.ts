// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-incident - once the treaty year rolls over

import { ApacReinsuranceIncident } from './apac-reinsurance-incident.model';

function checkIncidentNo(rec: Partial<ApacReinsuranceIncident>, errors: string[]): void {
  const value = rec.incidentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('incident no is required');
  } else if (value.length > 12) {
    errors.push('incident no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceIncident>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 10) {
    errors.push('reinsurance ref must be at most 10 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacReinsuranceIncident>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkPriority(rec: Partial<ApacReinsuranceIncident>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacReinsuranceIncident>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<ApacReinsuranceIncident>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<ApacReinsuranceIncident>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacReinsuranceIncident>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacReinsuranceIncident>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<ApacReinsuranceIncident>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacReinsuranceIncident>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateApacReinsuranceIncident(rec: Partial<ApacReinsuranceIncident>): string[] {
  const errors: string[] = [];
  checkIncidentNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkPriority(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCreatedBy(rec, errors);
  checkContactEmail(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCargoClass(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

