// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-shipment - when the surveyor report arrives

import { LiabilityShipment } from './liability-shipment.model';

function checkShipmentNo(rec: Partial<LiabilityShipment>, errors: string[]): void {
  const value = rec.shipmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('shipment no is required');
  } else if (value.length > 12) {
    errors.push('shipment no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityShipment>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkQuantity(rec: Partial<LiabilityShipment>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkExpiryDate(rec: Partial<LiabilityShipment>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<LiabilityShipment>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkVesselName(rec: Partial<LiabilityShipment>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPortOfLoading(rec: Partial<LiabilityShipment>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCargoClass(rec: Partial<LiabilityShipment>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkSurveyorRef(rec: Partial<LiabilityShipment>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<LiabilityShipment>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<LiabilityShipment>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkGrossAmount(rec: Partial<LiabilityShipment>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkLienFlag(rec: Partial<LiabilityShipment>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateLiabilityShipment(rec: Partial<LiabilityShipment>): string[] {
  const errors: string[] = [];
  checkShipmentNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkQuantity(rec, errors);
  checkExpiryDate(rec, errors);
  checkVoyageRef(rec, errors);
  checkVesselName(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCargoClass(rec, errors);
  checkSurveyorRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkRatePct(rec, errors);
  checkGrossAmount(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

