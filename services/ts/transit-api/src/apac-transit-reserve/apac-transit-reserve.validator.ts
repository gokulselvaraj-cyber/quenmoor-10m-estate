// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-reserve - before it reaches the ledger

import { ApacTransitReserve } from './apac-transit-reserve.model';

function checkReserveNo(rec: Partial<ApacTransitReserve>, errors: string[]): void {
  const value = rec.reserveNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reserve no is required');
  } else if (value.length > 12) {
    errors.push('reserve no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<ApacTransitReserve>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacTransitReserve>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<ApacTransitReserve>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkInsuredName(rec: Partial<ApacTransitReserve>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkLienFlag(rec: Partial<ApacTransitReserve>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkApprovedFlag(rec: Partial<ApacTransitReserve>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSurveyorRef(rec: Partial<ApacTransitReserve>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacTransitReserve>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateApacTransitReserve(rec: Partial<ApacTransitReserve>): string[] {
  const errors: string[] = [];
  checkReserveNo(rec, errors);
  checkTransitRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkVesselName(rec, errors);
  checkInsuredName(rec, errors);
  checkLienFlag(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

function checkVesselName2(rec: Partial<ApacTransitReserve>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

