// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-allocation - for the claims handler queue

import { EmeaFleetAllocation } from './emea-fleet-allocation.model';

function checkAllocationNo(rec: Partial<EmeaFleetAllocation>, errors: string[]): void {
  const value = rec.allocationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('allocation no is required');
  } else if (value.length > 12) {
    errors.push('allocation no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetAllocation>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 12) {
    errors.push('fleet ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaFleetAllocation>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaFleetAllocation>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaFleetAllocation>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaFleetAllocation>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPriority(rec: Partial<EmeaFleetAllocation>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaFleetAllocation>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaFleetAllocation>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

export function validateEmeaFleetAllocation(rec: Partial<EmeaFleetAllocation>): string[] {
  const errors: string[] = [];
  checkAllocationNo(rec, errors);
  checkFleetRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkCargoClass(rec, errors);
  checkVoyageRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPriority(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedTs(rec, errors);
  return errors;
}

