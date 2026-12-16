// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-binder - once the treaty year rolls over

import { EmeaLiabilityBinder } from './emea-liability-binder.model';

function checkBinderNo(rec: Partial<EmeaLiabilityBinder>, errors: string[]): void {
  const value = rec.binderNo;
  if (value === undefined || value.trim() === '') {
    errors.push('binder no is required');
  } else if (value.length > 12) {
    errors.push('binder no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityBinder>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaLiabilityBinder>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkRatePct(rec: Partial<EmeaLiabilityBinder>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaLiabilityBinder>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaLiabilityBinder>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaLiabilityBinder>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityBinder>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<EmeaLiabilityBinder>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaLiabilityBinder>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkVoyageRef(rec: Partial<EmeaLiabilityBinder>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateEmeaLiabilityBinder(rec: Partial<EmeaLiabilityBinder>): string[] {
  const errors: string[] = [];
  checkBinderNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkRatePct(rec, errors);
  checkPortOfLoading(rec, errors);
  checkBrokerRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCancelledFlag(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

