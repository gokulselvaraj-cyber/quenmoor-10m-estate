// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-tariff - for the nightly close

import { EmeaOffshoreTariff } from './emea-offshore-tariff.model';

function checkTariffNo(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  const value = rec.tariffNo;
  if (value === undefined || value.trim() === '') {
    errors.push('tariff no is required');
  } else if (value.length > 12) {
    errors.push('tariff no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkGrossAmount(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCreatedBy(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkLineCount(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaOffshoreTariff>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateEmeaOffshoreTariff(rec: Partial<EmeaOffshoreTariff>): string[] {
  const errors: string[] = [];
  checkTariffNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkSumInsured(rec, errors);
  checkCancelledFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkVesselName(rec, errors);
  checkLienFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkVoyageRef(rec, errors);
  checkLineCount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

