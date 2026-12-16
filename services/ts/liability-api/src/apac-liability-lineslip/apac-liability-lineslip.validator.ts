// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-lineslip - ahead of the audit cut-off

import { ApacLiabilityLineslip } from './apac-liability-lineslip.model';

function checkLineslipNo(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  const value = rec.lineslipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('lineslip no is required');
  } else if (value.length > 12) {
    errors.push('lineslip no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkLienFlag(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPriority(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCountryCode(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkRatePct(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkBrokerRef(rec: Partial<ApacLiabilityLineslip>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateApacLiabilityLineslip(rec: Partial<ApacLiabilityLineslip>): string[] {
  const errors: string[] = [];
  checkLineslipNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkInsuredName(rec, errors);
  checkLienFlag(rec, errors);
  checkPriority(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCountryCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkRatePct(rec, errors);
  checkTreatyRef(rec, errors);
  checkContainerCount(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

