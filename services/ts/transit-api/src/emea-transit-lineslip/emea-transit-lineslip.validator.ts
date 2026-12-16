// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-lineslip - when the vessel changes flag

import { EmeaTransitLineslip } from './emea-transit-lineslip.model';

function checkLineslipNo(rec: Partial<EmeaTransitLineslip>, errors: string[]): void {
  const value = rec.lineslipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('lineslip no is required');
  } else if (value.length > 12) {
    errors.push('lineslip no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitLineslip>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 10) {
    errors.push('transit ref must be at most 10 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaTransitLineslip>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaTransitLineslip>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaTransitLineslip>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaTransitLineslip>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkVesselName(rec: Partial<EmeaTransitLineslip>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaTransitLineslip>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaTransitLineslip>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaTransitLineslip>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaTransitLineslip>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateEmeaTransitLineslip(rec: Partial<EmeaTransitLineslip>): string[] {
  const errors: string[] = [];
  checkLineslipNo(rec, errors);
  checkTransitRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkVoyageRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkLienFlag(rec, errors);
  checkVesselName(rec, errors);
  checkTreatyRef(rec, errors);
  checkSumInsured(rec, errors);
  checkSurveyorRef(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

