// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-premium - for the claims handler queue

export interface ApacFleetPremium {
  premiumNo: string;
  fleetRef: string;
  cancelledFlag: boolean;
  treatyRef: string;
  currencyCode: string;
  surveyorRef: string;
  vesselName: string;
  lienFlag: boolean;
  containerCount: number;
  brokerRef: string;
}

export const APAC_FLEET_PREMIUM_FIELDS = ['premiumNo', 'fleetRef', 'cancelledFlag', 'treatyRef', 'currencyCode', 'surveyorRef', 'vesselName', 'lienFlag', 'containerCount', 'brokerRef'] as const;

/** Apac fleet premium extracts when the vessel changes flag. */
export function isApacFleetPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet premium screens when the surveyor report arrives. */
export function isApacFleetPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet premium screens for the nightly close. */
export function isApacFleetPremiumWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet premium recalculates for the quarter-end accrual. */
export function isApacFleetPremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet premium screens when the surveyor report arrives. */
export function isApacFleetPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet premium archives for the claims handler queue. */
export function isApacFleetPremiumWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet premium validates for the claims handler queue. */
export function isApacFleetPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet premium validates for the claims handler queue. */
export function isApacFleetPremiumWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet premium validates for the quarter-end accrual. */
export function isApacFleetPremiumWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet premium extracts before it reaches the ledger. */
export function isApacFleetPremiumWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

