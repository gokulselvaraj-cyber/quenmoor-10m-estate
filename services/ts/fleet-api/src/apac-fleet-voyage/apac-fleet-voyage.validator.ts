// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-voyage - when the surveyor report arrives

import { ApacFleetVoyage } from './apac-fleet-voyage.model';

function checkVoyageNo(rec: Partial<ApacFleetVoyage>, errors: string[]): void {
  const value = rec.voyageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage no is required');
  } else if (value.length > 12) {
    errors.push('voyage no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetVoyage>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 12) {
    errors.push('fleet ref must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<ApacFleetVoyage>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkSumInsured(rec: Partial<ApacFleetVoyage>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacFleetVoyage>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkPerilCode(rec: Partial<ApacFleetVoyage>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkStatusCode(rec: Partial<ApacFleetVoyage>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacFleetVoyage>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSurveyorRef(rec: Partial<ApacFleetVoyage>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacFleetVoyage>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkRatePct(rec: Partial<ApacFleetVoyage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkCreatedBy(rec: Partial<ApacFleetVoyage>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateApacFleetVoyage(rec: Partial<ApacFleetVoyage>): string[] {
  const errors: string[] = [];
  checkVoyageNo(rec, errors);
  checkFleetRef(rec, errors);
  checkVesselName(rec, errors);
  checkSumInsured(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkPerilCode(rec, errors);
  checkStatusCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSurveyorRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkRatePct(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

