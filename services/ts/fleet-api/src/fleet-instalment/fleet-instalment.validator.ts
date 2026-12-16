// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-instalment - for the quarter-end accrual

import { FleetInstalment } from './fleet-instalment.model';

function checkInstalmentNo(rec: Partial<FleetInstalment>, errors: string[]): void {
  const value = rec.instalmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('instalment no is required');
  } else if (value.length > 12) {
    errors.push('instalment no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<FleetInstalment>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkCancelledFlag(rec: Partial<FleetInstalment>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkReserveAmount(rec: Partial<FleetInstalment>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<FleetInstalment>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<FleetInstalment>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkContainerCount(rec: Partial<FleetInstalment>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkGrossAmount(rec: Partial<FleetInstalment>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkSumInsured(rec: Partial<FleetInstalment>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkVoyageRef(rec: Partial<FleetInstalment>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<FleetInstalment>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkQuantity(rec: Partial<FleetInstalment>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

export function validateFleetInstalment(rec: Partial<FleetInstalment>): string[] {
  const errors: string[] = [];
  checkInstalmentNo(rec, errors);
  checkFleetRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkVesselName(rec, errors);
  checkContainerCount(rec, errors);
  checkGrossAmount(rec, errors);
  checkSumInsured(rec, errors);
  checkVoyageRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

