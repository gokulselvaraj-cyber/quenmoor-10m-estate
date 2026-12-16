// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-warranty - once the treaty year rolls over

import { BrokerWarranty } from './broker-warranty.model';

function checkWarrantyNo(rec: Partial<BrokerWarranty>, errors: string[]): void {
  const value = rec.warrantyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('warranty no is required');
  } else if (value.length > 12) {
    errors.push('warranty no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerWarranty>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkInsuredName(rec: Partial<BrokerWarranty>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkContainerCount(rec: Partial<BrokerWarranty>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkVesselName(rec: Partial<BrokerWarranty>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkSumInsured(rec: Partial<BrokerWarranty>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<BrokerWarranty>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkDeductibleAmount(rec: Partial<BrokerWarranty>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<BrokerWarranty>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkContactEmail(rec: Partial<BrokerWarranty>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkApprovedFlag(rec: Partial<BrokerWarranty>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkVoyageRef(rec: Partial<BrokerWarranty>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateBrokerWarranty(rec: Partial<BrokerWarranty>): string[] {
  const errors: string[] = [];
  checkWarrantyNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkInsuredName(rec, errors);
  checkContainerCount(rec, errors);
  checkVesselName(rec, errors);
  checkSumInsured(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkApprovedFlag(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

function checkSumInsured2(rec: Partial<BrokerWarranty>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkSumInsured3(rec: Partial<BrokerWarranty>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

