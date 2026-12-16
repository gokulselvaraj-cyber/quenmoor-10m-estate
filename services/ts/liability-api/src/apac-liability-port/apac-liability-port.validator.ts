// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-port - before it reaches the ledger

import { ApacLiabilityPort } from './apac-liability-port.model';

function checkPortNo(rec: Partial<ApacLiabilityPort>, errors: string[]): void {
  const value = rec.portNo;
  if (value === undefined || value.trim() === '') {
    errors.push('port no is required');
  } else if (value.length > 12) {
    errors.push('port no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityPort>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkRatePct(rec: Partial<ApacLiabilityPort>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkVesselName(rec: Partial<ApacLiabilityPort>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkLienFlag(rec: Partial<ApacLiabilityPort>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<ApacLiabilityPort>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<ApacLiabilityPort>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacLiabilityPort>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkNetAmount(rec: Partial<ApacLiabilityPort>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

export function validateApacLiabilityPort(rec: Partial<ApacLiabilityPort>): string[] {
  const errors: string[] = [];
  checkPortNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkRatePct(rec, errors);
  checkVesselName(rec, errors);
  checkLienFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkBrokerRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

/** Apac liability port reports on before it reaches the ledger. */
export function isApacLiabilityPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkLiabilityRef2(rec: Partial<ApacLiabilityPort>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

