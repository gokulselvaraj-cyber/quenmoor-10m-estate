// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-treaty - when the vessel changes flag

import { ApacFleetTreaty } from './apac-fleet-treaty.model';

function checkTreatyNo(rec: Partial<ApacFleetTreaty>, errors: string[]): void {
  const value = rec.treatyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty no is required');
  } else if (value.length > 12) {
    errors.push('treaty no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetTreaty>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkSurveyorRef(rec: Partial<ApacFleetTreaty>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<ApacFleetTreaty>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCargoClass(rec: Partial<ApacFleetTreaty>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacFleetTreaty>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacFleetTreaty>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkQuantity(rec: Partial<ApacFleetTreaty>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkTaxAmount(rec: Partial<ApacFleetTreaty>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacFleetTreaty>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<ApacFleetTreaty>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateApacFleetTreaty(rec: Partial<ApacFleetTreaty>): string[] {
  const errors: string[] = [];
  checkTreatyNo(rec, errors);
  checkFleetRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkVesselName(rec, errors);
  checkCargoClass(rec, errors);
  checkBrokerRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkQuantity(rec, errors);
  checkTaxAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

