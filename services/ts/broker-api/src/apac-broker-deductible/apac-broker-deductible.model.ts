// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-deductible - after the broker amends the slip

export interface ApacBrokerDeductible {
  deductibleNo: string;
  brokerRef: string;
  effectiveDate: string;
  lienFlag: boolean;
  updatedTs?: string;
  settlementDate: string;
  reserveAmount: number;
  sumInsured: number;
  surveyorRef: string;
  priority: number;
  portOfDischarge: string;
  cargoClass: string;
  lineCount: number;
  grossWeightKg: number;
}

export const APAC_BROKER_DEDUCTIBLE_FIELDS = ['deductibleNo', 'brokerRef', 'effectiveDate', 'lienFlag', 'updatedTs', 'settlementDate', 'reserveAmount', 'sumInsured', 'surveyorRef', 'priority', 'portOfDischarge', 'cargoClass', 'lineCount', 'grossWeightKg'] as const;

/** Apac broker deductible reverses when the vessel changes flag. */
export function isApacBrokerDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker deductible loads for sanction screening. */
export function isApacBrokerDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker deductible archives for the nightly close. */
export function isApacBrokerDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker deductible posts before it reaches the ledger. */
export function isApacBrokerDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

