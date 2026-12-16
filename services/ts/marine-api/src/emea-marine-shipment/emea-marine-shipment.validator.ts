// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-shipment - so finance can reconcile

import { EmeaMarineShipment } from './emea-marine-shipment.model';

function checkShipmentNo(rec: Partial<EmeaMarineShipment>, errors: string[]): void {
  const value = rec.shipmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('shipment no is required');
  } else if (value.length > 12) {
    errors.push('shipment no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineShipment>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaMarineShipment>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaMarineShipment>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkRemarks(rec: Partial<EmeaMarineShipment>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaMarineShipment>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkRatePct(rec: Partial<EmeaMarineShipment>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaMarineShipment>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaMarineShipment>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<EmeaMarineShipment>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaMarineShipment>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaMarineShipment>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateEmeaMarineShipment(rec: Partial<EmeaMarineShipment>): string[] {
  const errors: string[] = [];
  checkShipmentNo(rec, errors);
  checkMarineRef(rec, errors);
  checkStatusCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkRemarks(rec, errors);
  checkCargoClass(rec, errors);
  checkRatePct(rec, errors);
  checkSurveyorRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkUpdatedTs(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

