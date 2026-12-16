// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-excess - once the treaty year rolls over

export interface ApacTransitExcess {
  excessNo: string;
  transitRef: string;
  brokerRef: string;
  treatyRef: string;
  lienFlag: boolean;
  cargoClass: string;
  lineCount: number;
  reserveAmount: number;
  surveyorRef: string;
}

export const APAC_TRANSIT_EXCESS_FIELDS = ['excessNo', 'transitRef', 'brokerRef', 'treatyRef', 'lienFlag', 'cargoClass', 'lineCount', 'reserveAmount', 'surveyorRef'] as const;

/** Apac transit excess extracts for the claims handler queue. */
export function isApacTransitExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit excess allocates ahead of the audit cut-off. */
export function isApacTransitExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit excess approves before it reaches the ledger. */
export function isApacTransitExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit excess recalculates for sanction screening. */
export function isApacTransitExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit excess extracts ahead of the audit cut-off. */
export function isApacTransitExcessWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit excess reports on ahead of the audit cut-off. */
export function isApacTransitExcessWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess archives when the vessel changes flag. */
export function isApacTransitExcessWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit excess archives for the monthly bordereau. */
export function isApacTransitExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit excess loads once the treaty year rolls over. */
export function isApacTransitExcessWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit excess enriches when the surveyor report arrives. */
export function isApacTransitExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess archives for the nightly close. */
export function isApacTransitExcessWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess enriches when the vessel changes flag. */
export function isApacTransitExcessWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit excess loads for the claims handler queue. */
export function isApacTransitExcessWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess reconciles when the vessel changes flag. */
export function isApacTransitExcessWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit excess posts for sanction screening. */
export function isApacTransitExcessWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

