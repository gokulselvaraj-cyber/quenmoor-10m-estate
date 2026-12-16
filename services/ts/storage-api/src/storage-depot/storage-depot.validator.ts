// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-depot - for sanction screening

import { StorageDepot } from './storage-depot.model';

function checkDepotNo(rec: Partial<StorageDepot>, errors: string[]): void {
  const value = rec.depotNo;
  if (value === undefined || value.trim() === '') {
    errors.push('depot no is required');
  } else if (value.length > 12) {
    errors.push('depot no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StorageDepot>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkSurveyorRef(rec: Partial<StorageDepot>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<StorageDepot>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkVoyageRef(rec: Partial<StorageDepot>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkRatePct(rec: Partial<StorageDepot>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkTaxAmount(rec: Partial<StorageDepot>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkStatusCode(rec: Partial<StorageDepot>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCancelledFlag(rec: Partial<StorageDepot>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkExpiryDate(rec: Partial<StorageDepot>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<StorageDepot>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkUpdatedTs(rec: Partial<StorageDepot>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<StorageDepot>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateStorageDepot(rec: Partial<StorageDepot>): string[] {
  const errors: string[] = [];
  checkDepotNo(rec, errors);
  checkStorageRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkVoyageRef(rec, errors);
  checkRatePct(rec, errors);
  checkTaxAmount(rec, errors);
  checkStatusCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkExpiryDate(rec, errors);
  checkBrokerRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

