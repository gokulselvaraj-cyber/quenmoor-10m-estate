// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-exposure - ahead of the audit cut-off

import { EmeaFleetExposure } from './emea-fleet-exposure.model';

function checkExposureNo(rec: Partial<EmeaFleetExposure>, errors: string[]): void {
  const value = rec.exposureNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exposure no is required');
  } else if (value.length > 12) {
    errors.push('exposure no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetExposure>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaFleetExposure>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<EmeaFleetExposure>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<EmeaFleetExposure>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaFleetExposure>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<EmeaFleetExposure>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaFleetExposure>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaFleetExposure>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaFleetExposure>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaFleetExposure(rec: Partial<EmeaFleetExposure>): string[] {
  const errors: string[] = [];
  checkExposureNo(rec, errors);
  checkFleetRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkExpiryDate(rec, errors);
  checkVoyageRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkCreatedBy(rec, errors);
  checkTreatyRef(rec, errors);
  checkNetAmount(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

