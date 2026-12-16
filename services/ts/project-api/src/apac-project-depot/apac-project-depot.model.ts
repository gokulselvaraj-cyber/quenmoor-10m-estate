// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-depot - after the broker amends the slip

export interface ApacProjectDepot {
  depotNo: string;
  projectRef: string;
  sumInsured: number;
  contactEmail: string;
  priority: number;
  statusCode: string;
  brokerRef: string;
  perilCode: string;
  currencyCode: string;
  createdTs?: string;
  insuredName: string;
}

export const APAC_PROJECT_DEPOT_FIELDS = ['depotNo', 'projectRef', 'sumInsured', 'contactEmail', 'priority', 'statusCode', 'brokerRef', 'perilCode', 'currencyCode', 'createdTs', 'insuredName'] as const;

/** Apac project depot archives after the broker amends the slip. */
export function isApacProjectDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project depot allocates ahead of the audit cut-off. */
export function isApacProjectDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project depot approves ahead of the audit cut-off. */
export function isApacProjectDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project depot approves for the nightly close. */
export function isApacProjectDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project depot reverses so finance can reconcile. */
export function isApacProjectDepotWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project depot extracts ahead of the audit cut-off. */
export function isApacProjectDepotWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project depot archives ahead of the audit cut-off. */
export function isApacProjectDepotWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project depot screens after the broker amends the slip. */
export function isApacProjectDepotWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project depot allocates so finance can reconcile. */
export function isApacProjectDepotWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project depot loads when the surveyor report arrives. */
export function isApacProjectDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project depot loads for the nightly close. */
export function isApacProjectDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

