// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-allocation - so finance can reconcile

import { LiabilityAllocation } from './liability-allocation.model';

function checkAllocationNo(rec: Partial<LiabilityAllocation>, errors: string[]): void {
  const value = rec.allocationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('allocation no is required');
  } else if (value.length > 12) {
    errors.push('allocation no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityAllocation>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<LiabilityAllocation>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<LiabilityAllocation>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkQuantity(rec: Partial<LiabilityAllocation>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkContactEmail(rec: Partial<LiabilityAllocation>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkLienFlag(rec: Partial<LiabilityAllocation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkExpiryDate(rec: Partial<LiabilityAllocation>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<LiabilityAllocation>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPortOfDischarge(rec: Partial<LiabilityAllocation>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkContainerCount(rec: Partial<LiabilityAllocation>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

export function validateLiabilityAllocation(rec: Partial<LiabilityAllocation>): string[] {
  const errors: string[] = [];
  checkAllocationNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkBrokerRef(rec, errors);
  checkQuantity(rec, errors);
  checkContactEmail(rec, errors);
  checkLienFlag(rec, errors);
  checkExpiryDate(rec, errors);
  checkVoyageRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkContainerCount(rec, errors);
  return errors;
}

