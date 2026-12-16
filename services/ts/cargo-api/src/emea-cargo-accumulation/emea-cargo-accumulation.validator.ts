// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-accumulation - before it reaches the ledger

import { EmeaCargoAccumulation } from './emea-cargo-accumulation.model';

function checkAccumulationNo(rec: Partial<EmeaCargoAccumulation>, errors: string[]): void {
  const value = rec.accumulationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('accumulation no is required');
  } else if (value.length > 12) {
    errors.push('accumulation no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoAccumulation>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaCargoAccumulation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPriority(rec: Partial<EmeaCargoAccumulation>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaCargoAccumulation>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaCargoAccumulation>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaCargoAccumulation>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<EmeaCargoAccumulation>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkRatePct(rec: Partial<EmeaCargoAccumulation>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaCargoAccumulation>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateEmeaCargoAccumulation(rec: Partial<EmeaCargoAccumulation>): string[] {
  const errors: string[] = [];
  checkAccumulationNo(rec, errors);
  checkCargoRef(rec, errors);
  checkLienFlag(rec, errors);
  checkPriority(rec, errors);
  checkVesselName(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkInsuredName(rec, errors);
  checkRatePct(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

