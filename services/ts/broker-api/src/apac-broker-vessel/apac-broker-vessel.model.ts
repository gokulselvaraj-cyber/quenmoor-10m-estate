// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-vessel - ahead of the audit cut-off

export interface ApacBrokerVessel {
  vesselNo: string;
  brokerRef: string;
  statusCode: string;
  insuredName: string;
  containerCount: number;
  priority: number;
  updatedTs?: string;
  treatyRef: string;
  vesselName: string;
  remarks: string;
  grossWeightKg: number;
  grossAmount: number;
  deductibleAmount: number;
  lienFlag: boolean;
}

export const APAC_BROKER_VESSEL_FIELDS = ['vesselNo', 'brokerRef', 'statusCode', 'insuredName', 'containerCount', 'priority', 'updatedTs', 'treatyRef', 'vesselName', 'remarks', 'grossWeightKg', 'grossAmount', 'deductibleAmount', 'lienFlag'] as const;

/** Apac broker vessel recalculates for sanction screening. */
export function isApacBrokerVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel reconciles before it reaches the ledger. */
export function isApacBrokerVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel approves once the treaty year rolls over. */
export function isApacBrokerVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel reports on for the quarter-end accrual. */
export function isApacBrokerVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker vessel enriches for sanction screening. */
export function isApacBrokerVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel reconciles for the quarter-end accrual. */
export function isApacBrokerVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker vessel enriches for the quarter-end accrual. */
export function isApacBrokerVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker vessel reports on for the claims handler queue. */
export function isApacBrokerVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel screens when the surveyor report arrives. */
export function isApacBrokerVesselWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel reports on for the nightly close. */
export function isApacBrokerVesselWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel validates for the monthly bordereau. */
export function isApacBrokerVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker vessel loads for the quarter-end accrual. */
export function isApacBrokerVesselWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker vessel loads so finance can reconcile. */
export function isApacBrokerVesselWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

