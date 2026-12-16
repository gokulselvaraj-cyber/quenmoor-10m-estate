// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-settlement - for the claims handler queue

import { EmeaStorageSettlement } from './emea-storage-settlement.model';

function checkSettlementNo(rec: Partial<EmeaStorageSettlement>, errors: string[]): void {
  const value = rec.settlementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('settlement no is required');
  } else if (value.length > 12) {
    errors.push('settlement no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<EmeaStorageSettlement>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaStorageSettlement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkVoyageRef(rec: Partial<EmeaStorageSettlement>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaStorageSettlement>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaStorageSettlement>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaStorageSettlement>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaStorageSettlement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaStorageSettlement>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaStorageSettlement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLienFlag(rec: Partial<EmeaStorageSettlement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaStorageSettlement(rec: Partial<EmeaStorageSettlement>): string[] {
  const errors: string[] = [];
  checkSettlementNo(rec, errors);
  checkStorageRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkVoyageRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkTreatyRef(rec, errors);
  checkStatusCode(rec, errors);
  checkCountryCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

function checkStatusCode2(rec: Partial<EmeaStorageSettlement>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

