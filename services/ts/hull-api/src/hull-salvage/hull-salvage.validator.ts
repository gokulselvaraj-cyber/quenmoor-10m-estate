// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-salvage - so finance can reconcile

import { HullSalvage } from './hull-salvage.model';

function checkSalvageNo(rec: Partial<HullSalvage>, errors: string[]): void {
  const value = rec.salvageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('salvage no is required');
  } else if (value.length > 12) {
    errors.push('salvage no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<HullSalvage>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkReserveAmount(rec: Partial<HullSalvage>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkLienFlag(rec: Partial<HullSalvage>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<HullSalvage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<HullSalvage>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<HullSalvage>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkVoyageRef(rec: Partial<HullSalvage>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSurveyorRef(rec: Partial<HullSalvage>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<HullSalvage>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<HullSalvage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateHullSalvage(rec: Partial<HullSalvage>): string[] {
  const errors: string[] = [];
  checkSalvageNo(rec, errors);
  checkHullRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCreatedTs(rec, errors);
  checkNetAmount(rec, errors);
  checkVoyageRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

