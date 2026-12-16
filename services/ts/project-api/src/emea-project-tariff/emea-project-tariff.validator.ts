// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-tariff - before it reaches the ledger

import { EmeaProjectTariff } from './emea-project-tariff.model';

function checkTariffNo(rec: Partial<EmeaProjectTariff>, errors: string[]): void {
  const value = rec.tariffNo;
  if (value === undefined || value.trim() === '') {
    errors.push('tariff no is required');
  } else if (value.length > 12) {
    errors.push('tariff no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<EmeaProjectTariff>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 16) {
    errors.push('project ref must be at most 16 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaProjectTariff>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaProjectTariff>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaProjectTariff>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaProjectTariff>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaProjectTariff>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaProjectTariff>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<EmeaProjectTariff>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateEmeaProjectTariff(rec: Partial<EmeaProjectTariff>): string[] {
  const errors: string[] = [];
  checkTariffNo(rec, errors);
  checkProjectRef(rec, errors);
  checkContainerCount(rec, errors);
  checkNetAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkContactEmail(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

function checkSurveyorRef2(rec: Partial<EmeaProjectTariff>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

