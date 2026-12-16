// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-excess - once the treaty year rolls over

import { FleetExcess } from './fleet-excess.model';

function checkExcessNo(rec: Partial<FleetExcess>, errors: string[]): void {
  const value = rec.excessNo;
  if (value === undefined || value.trim() === '') {
    errors.push('excess no is required');
  } else if (value.length > 12) {
    errors.push('excess no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<FleetExcess>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkBrokerRef(rec: Partial<FleetExcess>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkApprovedFlag(rec: Partial<FleetExcess>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkRatePct(rec: Partial<FleetExcess>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkSumInsured(rec: Partial<FleetExcess>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCancelledFlag(rec: Partial<FleetExcess>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLienFlag(rec: Partial<FleetExcess>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContactEmail(rec: Partial<FleetExcess>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPriority(rec: Partial<FleetExcess>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

export function validateFleetExcess(rec: Partial<FleetExcess>): string[] {
  const errors: string[] = [];
  checkExcessNo(rec, errors);
  checkFleetRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkRatePct(rec, errors);
  checkSumInsured(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLienFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

function checkBrokerRef2(rec: Partial<FleetExcess>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkLienFlag2(rec: Partial<FleetExcess>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

/** Fleet excess reconciles before it reaches the ledger. */
export function isFleetExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

