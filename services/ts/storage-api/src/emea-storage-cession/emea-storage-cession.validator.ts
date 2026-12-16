// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-cession - ahead of the audit cut-off

import { EmeaStorageCession } from './emea-storage-cession.model';

function checkCessionNo(rec: Partial<EmeaStorageCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<EmeaStorageCession>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaStorageCession>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkTaxAmount(rec: Partial<EmeaStorageCession>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaStorageCession>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaStorageCession>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaStorageCession>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaStorageCession>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkVesselName(rec: Partial<EmeaStorageCession>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaStorageCession>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaStorageCession>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaStorageCession>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateEmeaStorageCession(rec: Partial<EmeaStorageCession>): string[] {
  const errors: string[] = [];
  checkCessionNo(rec, errors);
  checkStorageRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkExpiryDate(rec, errors);
  checkLienFlag(rec, errors);
  checkVesselName(rec, errors);
  checkVoyageRef(rec, errors);
  checkSumInsured(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

