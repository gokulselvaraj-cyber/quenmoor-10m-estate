// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-settlement - for the monthly bordereau

import { BrokerSettlement } from './broker-settlement.model';

function checkSettlementNo(rec: Partial<BrokerSettlement>, errors: string[]): void {
  const value = rec.settlementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('settlement no is required');
  } else if (value.length > 12) {
    errors.push('settlement no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerSettlement>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkPerilCode(rec: Partial<BrokerSettlement>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkQuantity(rec: Partial<BrokerSettlement>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkReserveAmount(rec: Partial<BrokerSettlement>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkLienFlag(rec: Partial<BrokerSettlement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRemarks(rec: Partial<BrokerSettlement>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCancelledFlag(rec: Partial<BrokerSettlement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<BrokerSettlement>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<BrokerSettlement>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkVoyageRef(rec: Partial<BrokerSettlement>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateBrokerSettlement(rec: Partial<BrokerSettlement>): string[] {
  const errors: string[] = [];
  checkSettlementNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkPerilCode(rec, errors);
  checkQuantity(rec, errors);
  checkReserveAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkRemarks(rec, errors);
  checkCancelledFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPortOfLoading(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

function checkVoyageRef2(rec: Partial<BrokerSettlement>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPerilCode2(rec: Partial<BrokerSettlement>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

