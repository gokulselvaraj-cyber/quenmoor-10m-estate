// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-vessel - for the nightly close

import { EmeaHullVessel } from './emea-hull-vessel.model';

function checkVesselNo(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  const value = rec.vesselNo;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel no is required');
  } else if (value.length > 12) {
    errors.push('vessel no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkApprovedFlag(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<EmeaHullVessel>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateEmeaHullVessel(rec: Partial<EmeaHullVessel>): string[] {
  const errors: string[] = [];
  checkVesselNo(rec, errors);
  checkHullRef(rec, errors);
  checkContainerCount(rec, errors);
  checkRatePct(rec, errors);
  checkSumInsured(rec, errors);
  checkBrokerRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCountryCode(rec, errors);
  checkPerilCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLienFlag(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

