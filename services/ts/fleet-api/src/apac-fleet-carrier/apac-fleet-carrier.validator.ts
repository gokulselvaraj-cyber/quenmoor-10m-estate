// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-carrier - when the surveyor report arrives

import { ApacFleetCarrier } from './apac-fleet-carrier.model';

function checkCarrierNo(rec: Partial<ApacFleetCarrier>, errors: string[]): void {
  const value = rec.carrierNo;
  if (value === undefined || value.trim() === '') {
    errors.push('carrier no is required');
  } else if (value.length > 12) {
    errors.push('carrier no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetCarrier>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkLienFlag(rec: Partial<ApacFleetCarrier>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContactEmail(rec: Partial<ApacFleetCarrier>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkSurveyorRef(rec: Partial<ApacFleetCarrier>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacFleetCarrier>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacFleetCarrier>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<ApacFleetCarrier>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacFleetCarrier>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkBrokerRef(rec: Partial<ApacFleetCarrier>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacFleetCarrier>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacFleetCarrier>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateApacFleetCarrier(rec: Partial<ApacFleetCarrier>): string[] {
  const errors: string[] = [];
  checkCarrierNo(rec, errors);
  checkFleetRef(rec, errors);
  checkLienFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkSurveyorRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkPerilCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkBrokerRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

