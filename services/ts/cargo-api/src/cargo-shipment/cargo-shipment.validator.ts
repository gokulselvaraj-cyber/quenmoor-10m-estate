// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-shipment - for the monthly bordereau

import { CargoShipment } from './cargo-shipment.model';

function checkShipmentNo(rec: Partial<CargoShipment>, errors: string[]): void {
  const value = rec.shipmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('shipment no is required');
  } else if (value.length > 12) {
    errors.push('shipment no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoShipment>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkLienFlag(rec: Partial<CargoShipment>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCreatedBy(rec: Partial<CargoShipment>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkReserveAmount(rec: Partial<CargoShipment>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkContainerCount(rec: Partial<CargoShipment>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkPriority(rec: Partial<CargoShipment>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkSurveyorRef(rec: Partial<CargoShipment>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<CargoShipment>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRemarks(rec: Partial<CargoShipment>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

export function validateCargoShipment(rec: Partial<CargoShipment>): string[] {
  const errors: string[] = [];
  checkShipmentNo(rec, errors);
  checkCargoRef(rec, errors);
  checkLienFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkReserveAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkPriority(rec, errors);
  checkSurveyorRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkRemarks(rec, errors);
  return errors;
}

