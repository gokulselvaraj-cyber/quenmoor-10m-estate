// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-vessel - once the treaty year rolls over

import { CargoVessel } from './cargo-vessel.model';

function checkVesselNo(rec: Partial<CargoVessel>, errors: string[]): void {
  const value = rec.vesselNo;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel no is required');
  } else if (value.length > 12) {
    errors.push('vessel no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoVessel>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

function checkPerilCode(rec: Partial<CargoVessel>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkNetAmount(rec: Partial<CargoVessel>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<CargoVessel>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<CargoVessel>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkVoyageRef(rec: Partial<CargoVessel>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPortOfLoading(rec: Partial<CargoVessel>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkReserveAmount(rec: Partial<CargoVessel>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<CargoVessel>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkRatePct(rec: Partial<CargoVessel>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkApprovedFlag(rec: Partial<CargoVessel>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkVesselName(rec: Partial<CargoVessel>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateCargoVessel(rec: Partial<CargoVessel>): string[] {
  const errors: string[] = [];
  checkVesselNo(rec, errors);
  checkCargoRef(rec, errors);
  checkPerilCode(rec, errors);
  checkNetAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkVoyageRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkReserveAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkRatePct(rec, errors);
  checkApprovedFlag(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

