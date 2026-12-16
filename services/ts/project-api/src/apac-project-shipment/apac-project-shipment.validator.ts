// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-shipment - for the claims handler queue

import { ApacProjectShipment } from './apac-project-shipment.model';

function checkShipmentNo(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.shipmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('shipment no is required');
  } else if (value.length > 12) {
    errors.push('shipment no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 16) {
    errors.push('project ref must be at most 16 characters');
  }
}

function checkRatePct(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkExpiryDate(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkNetAmount(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkRemarks(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkPriority(rec: Partial<ApacProjectShipment>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

export function validateApacProjectShipment(rec: Partial<ApacProjectShipment>): string[] {
  const errors: string[] = [];
  checkShipmentNo(rec, errors);
  checkProjectRef(rec, errors);
  checkRatePct(rec, errors);
  checkExpiryDate(rec, errors);
  checkPerilCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkNetAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkUpdatedTs(rec, errors);
  checkVesselName(rec, errors);
  checkRemarks(rec, errors);
  checkGrossAmount(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

