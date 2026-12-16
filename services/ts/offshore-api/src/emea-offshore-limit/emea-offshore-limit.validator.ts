// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-limit - for sanction screening

import { EmeaOffshoreLimit } from './emea-offshore-limit.model';

function checkLimitNo(rec: Partial<EmeaOffshoreLimit>, errors: string[]): void {
  const value = rec.limitNo;
  if (value === undefined || value.trim() === '') {
    errors.push('limit no is required');
  } else if (value.length > 12) {
    errors.push('limit no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreLimit>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaOffshoreLimit>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaOffshoreLimit>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaOffshoreLimit>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaOffshoreLimit>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaOffshoreLimit>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<EmeaOffshoreLimit>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaOffshoreLimit>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaOffshoreLimit>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkQuantity(rec: Partial<EmeaOffshoreLimit>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

export function validateEmeaOffshoreLimit(rec: Partial<EmeaOffshoreLimit>): string[] {
  const errors: string[] = [];
  checkLimitNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkPerilCode(rec, errors);
  checkStatusCode(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCreatedBy(rec, errors);
  checkCreatedTs(rec, errors);
  checkVesselName(rec, errors);
  checkSurveyorRef(rec, errors);
  checkContactEmail(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

