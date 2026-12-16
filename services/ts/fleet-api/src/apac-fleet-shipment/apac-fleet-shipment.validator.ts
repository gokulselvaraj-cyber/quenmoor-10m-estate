// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-shipment - when the surveyor report arrives

import { ApacFleetShipment } from './apac-fleet-shipment.model';

function checkShipmentNo(rec: Partial<ApacFleetShipment>, errors: string[]): void {
  const value = rec.shipmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('shipment no is required');
  } else if (value.length > 12) {
    errors.push('shipment no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetShipment>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkLienFlag(rec: Partial<ApacFleetShipment>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCountryCode(rec: Partial<ApacFleetShipment>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacFleetShipment>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPriority(rec: Partial<ApacFleetShipment>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacFleetShipment>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<ApacFleetShipment>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkVesselName(rec: Partial<ApacFleetShipment>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPortOfLoading(rec: Partial<ApacFleetShipment>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkSumInsured(rec: Partial<ApacFleetShipment>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

export function validateApacFleetShipment(rec: Partial<ApacFleetShipment>): string[] {
  const errors: string[] = [];
  checkShipmentNo(rec, errors);
  checkFleetRef(rec, errors);
  checkLienFlag(rec, errors);
  checkCountryCode(rec, errors);
  checkCreatedTs(rec, errors);
  checkPriority(rec, errors);
  checkUpdatedTs(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkVesselName(rec, errors);
  checkPortOfLoading(rec, errors);
  checkSumInsured(rec, errors);
  return errors;
}

