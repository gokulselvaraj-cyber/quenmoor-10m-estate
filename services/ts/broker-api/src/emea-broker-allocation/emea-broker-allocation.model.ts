// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-allocation - when the surveyor report arrives

export interface EmeaBrokerAllocation {
  allocationNo: string;
  brokerRef: string;
  deductibleAmount: number;
  sumInsured: number;
  perilCode: string;
  insuredName: string;
  voyageRef: string;
  createdBy: string;
  portOfDischarge: string;
  createdTs?: string;
  countryCode: string;
  priority: number;
  grossAmount: number;
}

export const EMEA_BROKER_ALLOCATION_FIELDS = ['allocationNo', 'brokerRef', 'deductibleAmount', 'sumInsured', 'perilCode', 'insuredName', 'voyageRef', 'createdBy', 'portOfDischarge', 'createdTs', 'countryCode', 'priority', 'grossAmount'] as const;

/** Emea broker allocation extracts for sanction screening. */
export function isEmeaBrokerAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker allocation posts for the nightly close. */
export function isEmeaBrokerAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker allocation reports on before it reaches the ledger. */
export function isEmeaBrokerAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker allocation reconciles for the quarter-end accrual. */
export function isEmeaBrokerAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker allocation posts for the nightly close. */
export function isEmeaBrokerAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker allocation flags when the surveyor report arrives. */
export function isEmeaBrokerAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

