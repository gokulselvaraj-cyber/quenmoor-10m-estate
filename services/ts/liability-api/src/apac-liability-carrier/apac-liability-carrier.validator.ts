// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-carrier - once the treaty year rolls over

import { ApacLiabilityCarrier } from './apac-liability-carrier.model';

function checkCarrierNo(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  const value = rec.carrierNo;
  if (value === undefined || value.trim() === '') {
    errors.push('carrier no is required');
  } else if (value.length > 12) {
    errors.push('carrier no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkPriority(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkRatePct(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkRemarks(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkPerilCode(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCargoClass(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkSurveyorRef(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacLiabilityCarrier>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateApacLiabilityCarrier(rec: Partial<ApacLiabilityCarrier>): string[] {
  const errors: string[] = [];
  checkCarrierNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkInsuredName(rec, errors);
  checkPriority(rec, errors);
  checkRatePct(rec, errors);
  checkRemarks(rec, errors);
  checkPerilCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkCargoClass(rec, errors);
  checkSurveyorRef(rec, errors);
  checkNetAmount(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

