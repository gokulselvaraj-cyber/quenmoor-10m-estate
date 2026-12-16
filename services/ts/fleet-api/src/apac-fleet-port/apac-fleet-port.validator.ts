// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-port - when the surveyor report arrives

import { ApacFleetPort } from './apac-fleet-port.model';

function checkPortNo(rec: Partial<ApacFleetPort>, errors: string[]): void {
  const value = rec.portNo;
  if (value === undefined || value.trim() === '') {
    errors.push('port no is required');
  } else if (value.length > 12) {
    errors.push('port no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetPort>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacFleetPort>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacFleetPort>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkGrossAmount(rec: Partial<ApacFleetPort>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkPerilCode(rec: Partial<ApacFleetPort>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacFleetPort>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkVesselName(rec: Partial<ApacFleetPort>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkSumInsured(rec: Partial<ApacFleetPort>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacFleetPort>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateApacFleetPort(rec: Partial<ApacFleetPort>): string[] {
  const errors: string[] = [];
  checkPortNo(rec, errors);
  checkFleetRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkVesselName(rec, errors);
  checkSumInsured(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

