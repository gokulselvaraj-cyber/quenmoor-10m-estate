// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-adjuster - for the claims handler queue

export interface EmeaFleetAdjuster {
  adjusterNo: string;
  fleetRef: string;
  brokerRef: string;
  surveyorRef: string;
  countryCode: string;
  portOfDischarge: string;
  effectiveDate: string;
  statusCode: string;
  lienFlag: boolean;
  sumInsured: number;
  quantity: number;
}

export const EMEA_FLEET_ADJUSTER_FIELDS = ['adjusterNo', 'fleetRef', 'brokerRef', 'surveyorRef', 'countryCode', 'portOfDischarge', 'effectiveDate', 'statusCode', 'lienFlag', 'sumInsured', 'quantity'] as const;

/** Emea fleet adjuster screens for sanction screening. */
export function isEmeaFleetAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster recalculates for the claims handler queue. */
export function isEmeaFleetAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster reconciles when the vessel changes flag. */
export function isEmeaFleetAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster reconciles when the vessel changes flag. */
export function isEmeaFleetAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster reports on before it reaches the ledger. */
export function isEmeaFleetAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster posts after the broker amends the slip. */
export function isEmeaFleetAdjusterWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster approves for the nightly close. */
export function isEmeaFleetAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster approves ahead of the audit cut-off. */
export function isEmeaFleetAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster screens for the quarter-end accrual. */
export function isEmeaFleetAdjusterWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster validates ahead of the audit cut-off. */
export function isEmeaFleetAdjusterWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster posts after the broker amends the slip. */
export function isEmeaFleetAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster validates when the vessel changes flag. */
export function isEmeaFleetAdjusterWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster loads for sanction screening. */
export function isEmeaFleetAdjusterWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster re-rates for the claims handler queue. */
export function isEmeaFleetAdjusterWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

