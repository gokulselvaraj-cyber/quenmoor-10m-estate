// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-hold - when the vessel changes flag

export interface ApacHullHold {
  holdNo: string;
  hullRef: string;
  voyageRef: string;
  deductibleAmount: number;
  lienFlag: boolean;
  netAmount: number;
  treatyRef: string;
  grossAmount: number;
  sumInsured: number;
  portOfLoading: string;
  containerCount: number;
  countryCode: string;
  surveyorRef: string;
}

export const APAC_HULL_HOLD_FIELDS = ['holdNo', 'hullRef', 'voyageRef', 'deductibleAmount', 'lienFlag', 'netAmount', 'treatyRef', 'grossAmount', 'sumInsured', 'portOfLoading', 'containerCount', 'countryCode', 'surveyorRef'] as const;

/** Apac hull hold flags after the broker amends the slip. */
export function isApacHullHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull hold posts so finance can reconcile. */
export function isApacHullHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull hold loads once the treaty year rolls over. */
export function isApacHullHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull hold extracts when the vessel changes flag. */
export function isApacHullHoldWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull hold extracts for the nightly close. */
export function isApacHullHoldWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull hold archives once the treaty year rolls over. */
export function isApacHullHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull hold archives ahead of the audit cut-off. */
export function isApacHullHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull hold approves so finance can reconcile. */
export function isApacHullHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull hold reconciles so finance can reconcile. */
export function isApacHullHoldWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull hold flags after the broker amends the slip. */
export function isApacHullHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull hold validates for the nightly close. */
export function isApacHullHoldWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull hold extracts once the treaty year rolls over. */
export function isApacHullHoldWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

