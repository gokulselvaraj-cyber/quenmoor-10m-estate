// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-vessel - so finance can reconcile

import { HullVessel } from './hull-vessel.model';

function checkVesselNo(rec: Partial<HullVessel>, errors: string[]): void {
  const value = rec.vesselNo;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel no is required');
  } else if (value.length > 12) {
    errors.push('vessel no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<HullVessel>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkRatePct(rec: Partial<HullVessel>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<HullVessel>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCreatedBy(rec: Partial<HullVessel>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<HullVessel>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkContainerCount(rec: Partial<HullVessel>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkLienFlag(rec: Partial<HullVessel>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkBrokerRef(rec: Partial<HullVessel>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkVoyageRef(rec: Partial<HullVessel>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateHullVessel(rec: Partial<HullVessel>): string[] {
  const errors: string[] = [];
  checkVesselNo(rec, errors);
  checkHullRef(rec, errors);
  checkRatePct(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCreatedBy(rec, errors);
  checkCancelledFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkLienFlag(rec, errors);
  checkBrokerRef(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

