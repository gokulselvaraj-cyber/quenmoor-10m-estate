// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-incident - when the vessel changes flag

import { EmeaTransitIncident } from './emea-transit-incident.model';

function checkIncidentNo(rec: Partial<EmeaTransitIncident>, errors: string[]): void {
  const value = rec.incidentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('incident no is required');
  } else if (value.length > 12) {
    errors.push('incident no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitIncident>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaTransitIncident>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaTransitIncident>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaTransitIncident>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<EmeaTransitIncident>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaTransitIncident>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPerilCode(rec: Partial<EmeaTransitIncident>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaTransitIncident>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

export function validateEmeaTransitIncident(rec: Partial<EmeaTransitIncident>): string[] {
  const errors: string[] = [];
  checkIncidentNo(rec, errors);
  checkTransitRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkNetAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkBrokerRef(rec, errors);
  checkLienFlag(rec, errors);
  checkPerilCode(rec, errors);
  checkCountryCode(rec, errors);
  return errors;
}

