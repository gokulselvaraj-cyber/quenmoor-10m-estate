// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-manifest - once the treaty year rolls over

import { FleetManifest } from './fleet-manifest.model';

function checkManifestNo(rec: Partial<FleetManifest>, errors: string[]): void {
  const value = rec.manifestNo;
  if (value === undefined || value.trim() === '') {
    errors.push('manifest no is required');
  } else if (value.length > 12) {
    errors.push('manifest no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<FleetManifest>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkSettlementDate(rec: Partial<FleetManifest>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRemarks(rec: Partial<FleetManifest>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkContactEmail(rec: Partial<FleetManifest>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkVoyageRef(rec: Partial<FleetManifest>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkReserveAmount(rec: Partial<FleetManifest>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkNetAmount(rec: Partial<FleetManifest>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<FleetManifest>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<FleetManifest>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

export function validateFleetManifest(rec: Partial<FleetManifest>): string[] {
  const errors: string[] = [];
  checkManifestNo(rec, errors);
  checkFleetRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkRemarks(rec, errors);
  checkContactEmail(rec, errors);
  checkVoyageRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkExpiryDate(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

