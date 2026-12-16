// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-incident - for sanction screening

import { EmeaReinsuranceIncident } from './emea-reinsurance-incident.model';

function checkIncidentNo(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  const value = rec.incidentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('incident no is required');
  } else if (value.length > 12) {
    errors.push('incident no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkReserveAmount(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRemarks(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateEmeaReinsuranceIncident(rec: Partial<EmeaReinsuranceIncident>): string[] {
  const errors: string[] = [];
  checkIncidentNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkStatusCode(rec, errors);
  checkCountryCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkLienFlag(rec, errors);
  checkRemarks(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

function checkCancelledFlag2(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCancelledFlag3(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCancelledFlag4(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCancelledFlag5(rec: Partial<EmeaReinsuranceIncident>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

