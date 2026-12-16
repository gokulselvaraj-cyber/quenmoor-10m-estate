// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-settlement - so finance can reconcile

import { InlandSettlement } from './inland-settlement.model';

function checkSettlementNo(rec: Partial<InlandSettlement>, errors: string[]): void {
  const value = rec.settlementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('settlement no is required');
  } else if (value.length > 12) {
    errors.push('settlement no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<InlandSettlement>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<InlandSettlement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLienFlag(rec: Partial<InlandSettlement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<InlandSettlement>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<InlandSettlement>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<InlandSettlement>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkVoyageRef(rec: Partial<InlandSettlement>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPriority(rec: Partial<InlandSettlement>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkBrokerRef(rec: Partial<InlandSettlement>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateInlandSettlement(rec: Partial<InlandSettlement>): string[] {
  const errors: string[] = [];
  checkSettlementNo(rec, errors);
  checkInlandRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLienFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCreatedBy(rec, errors);
  checkContainerCount(rec, errors);
  checkVoyageRef(rec, errors);
  checkPriority(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

