// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-voyage - when the surveyor report arrives

import { EmeaReinsuranceVoyage } from './emea-reinsurance-voyage.model';

function checkVoyageNo(rec: Partial<EmeaReinsuranceVoyage>, errors: string[]): void {
  const value = rec.voyageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage no is required');
  } else if (value.length > 12) {
    errors.push('voyage no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceVoyage>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaReinsuranceVoyage>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaReinsuranceVoyage>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkVesselName(rec: Partial<EmeaReinsuranceVoyage>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaReinsuranceVoyage>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaReinsuranceVoyage>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaReinsuranceVoyage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaReinsuranceVoyage>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

export function validateEmeaReinsuranceVoyage(rec: Partial<EmeaReinsuranceVoyage>): string[] {
  const errors: string[] = [];
  checkVoyageNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkPerilCode(rec, errors);
  checkStatusCode(rec, errors);
  checkVesselName(rec, errors);
  checkCreatedTs(rec, errors);
  checkContainerCount(rec, errors);
  checkRatePct(rec, errors);
  checkRemarks(rec, errors);
  return errors;
}

