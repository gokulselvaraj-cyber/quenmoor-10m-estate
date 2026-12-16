// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-lineslip - for the nightly close

import { ApacStorageLineslip } from './apac-storage-lineslip.model';

function checkLineslipNo(rec: Partial<ApacStorageLineslip>, errors: string[]): void {
  const value = rec.lineslipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('lineslip no is required');
  } else if (value.length > 12) {
    errors.push('lineslip no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<ApacStorageLineslip>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 16) {
    errors.push('storage ref must be at most 16 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacStorageLineslip>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkVesselName(rec: Partial<ApacStorageLineslip>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkSurveyorRef(rec: Partial<ApacStorageLineslip>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<ApacStorageLineslip>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkNetAmount(rec: Partial<ApacStorageLineslip>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkPriority(rec: Partial<ApacStorageLineslip>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacStorageLineslip>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacStorageLineslip>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateApacStorageLineslip(rec: Partial<ApacStorageLineslip>): string[] {
  const errors: string[] = [];
  checkLineslipNo(rec, errors);
  checkStorageRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkVesselName(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLienFlag(rec, errors);
  checkNetAmount(rec, errors);
  checkPriority(rec, errors);
  checkContactEmail(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

