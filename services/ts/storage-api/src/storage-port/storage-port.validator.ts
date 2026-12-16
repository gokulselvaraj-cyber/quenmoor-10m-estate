// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-port - for the nightly close

import { StoragePort } from './storage-port.model';

function checkPortNo(rec: Partial<StoragePort>, errors: string[]): void {
  const value = rec.portNo;
  if (value === undefined || value.trim() === '') {
    errors.push('port no is required');
  } else if (value.length > 12) {
    errors.push('port no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StoragePort>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<StoragePort>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkUpdatedTs(rec: Partial<StoragePort>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<StoragePort>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCargoClass(rec: Partial<StoragePort>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkQuantity(rec: Partial<StoragePort>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkContactEmail(rec: Partial<StoragePort>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkSurveyorRef(rec: Partial<StoragePort>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<StoragePort>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<StoragePort>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkVoyageRef(rec: Partial<StoragePort>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateStoragePort(rec: Partial<StoragePort>): string[] {
  const errors: string[] = [];
  checkPortNo(rec, errors);
  checkStorageRef(rec, errors);
  checkCountryCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCreatedBy(rec, errors);
  checkCargoClass(rec, errors);
  checkQuantity(rec, errors);
  checkContactEmail(rec, errors);
  checkSurveyorRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkInsuredName(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

