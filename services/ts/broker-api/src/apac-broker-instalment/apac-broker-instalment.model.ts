// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-instalment - before it reaches the ledger

export interface ApacBrokerInstalment {
  instalmentNo: string;
  brokerRef: string;
  grossAmount: number;
  portOfDischarge: string;
  createdBy: string;
  cancelledFlag: boolean;
  ratePct: number;
  expiryDate: string;
  currencyCode: string;
  remarks: string;
  cargoClass: string;
  taxAmount: number;
  containerCount: number;
  portOfLoading: string;
}

export const APAC_BROKER_INSTALMENT_FIELDS = ['instalmentNo', 'brokerRef', 'grossAmount', 'portOfDischarge', 'createdBy', 'cancelledFlag', 'ratePct', 'expiryDate', 'currencyCode', 'remarks', 'cargoClass', 'taxAmount', 'containerCount', 'portOfLoading'] as const;

/** Apac broker instalment reverses for sanction screening. */
export function isApacBrokerInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment reconciles once the treaty year rolls over. */
export function isApacBrokerInstalmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker instalment approves when the vessel changes flag. */
export function isApacBrokerInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment reconciles ahead of the audit cut-off. */
export function isApacBrokerInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker instalment re-rates after the broker amends the slip. */
export function isApacBrokerInstalmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment recalculates for the nightly close. */
export function isApacBrokerInstalmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

