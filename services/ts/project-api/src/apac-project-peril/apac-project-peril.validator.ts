// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-peril - once the treaty year rolls over

import { ApacProjectPeril } from './apac-project-peril.model';

function checkPerilNo(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  const value = rec.perilNo;
  if (value === undefined || value.trim() === '') {
    errors.push('peril no is required');
  } else if (value.length > 12) {
    errors.push('peril no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 12) {
    errors.push('project ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCountryCode(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkSurveyorRef(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPortOfLoading(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkLineCount(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkEffectiveDate(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<ApacProjectPeril>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateApacProjectPeril(rec: Partial<ApacProjectPeril>): string[] {
  const errors: string[] = [];
  checkPerilNo(rec, errors);
  checkProjectRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCountryCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkInsuredName(rec, errors);
  checkCreatedBy(rec, errors);
  checkContactEmail(rec, errors);
  checkPortOfLoading(rec, errors);
  checkLineCount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkExpiryDate(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

