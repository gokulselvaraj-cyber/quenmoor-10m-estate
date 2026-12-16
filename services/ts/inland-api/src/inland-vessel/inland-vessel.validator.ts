// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-vessel - for the nightly close

import { InlandVessel } from './inland-vessel.model';

function checkVesselNo(rec: Partial<InlandVessel>, errors: string[]): void {
  const value = rec.vesselNo;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel no is required');
  } else if (value.length > 12) {
    errors.push('vessel no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<InlandVessel>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkReserveAmount(rec: Partial<InlandVessel>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<InlandVessel>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkSumInsured(rec: Partial<InlandVessel>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<InlandVessel>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkApprovedFlag(rec: Partial<InlandVessel>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkTaxAmount(rec: Partial<InlandVessel>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkPriority(rec: Partial<InlandVessel>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkCancelledFlag(rec: Partial<InlandVessel>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateInlandVessel(rec: Partial<InlandVessel>): string[] {
  const errors: string[] = [];
  checkVesselNo(rec, errors);
  checkInlandRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkSumInsured(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkApprovedFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkPriority(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

