// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-voyage - for the claims handler queue

export interface ApacProjectVoyage {
  voyageNo: string;
  projectRef: string;
  vesselName: string;
  portOfDischarge: string;
  insuredName: string;
  grossWeightKg: number;
  priority: number;
  voyageRef: string;
  settlementDate: string;
}

export const APAC_PROJECT_VOYAGE_FIELDS = ['voyageNo', 'projectRef', 'vesselName', 'portOfDischarge', 'insuredName', 'grossWeightKg', 'priority', 'voyageRef', 'settlementDate'] as const;

/** Apac project voyage reconciles for the nightly close. */
export function isApacProjectVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project voyage re-rates once the treaty year rolls over. */
export function isApacProjectVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage approves for the claims handler queue. */
export function isApacProjectVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project voyage archives when the vessel changes flag. */
export function isApacProjectVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage enriches for sanction screening. */
export function isApacProjectVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage reconciles after the broker amends the slip. */
export function isApacProjectVoyageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project voyage loads so finance can reconcile. */
export function isApacProjectVoyageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project voyage screens after the broker amends the slip. */
export function isApacProjectVoyageWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project voyage approves ahead of the audit cut-off. */
export function isApacProjectVoyageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project voyage flags for sanction screening. */
export function isApacProjectVoyageWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project voyage reports on so finance can reconcile. */
export function isApacProjectVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage reports on when the surveyor report arrives. */
export function isApacProjectVoyageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage enriches for the quarter-end accrual. */
export function isApacProjectVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage flags for the claims handler queue. */
export function isApacProjectVoyageWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage validates so finance can reconcile. */
export function isApacProjectVoyageWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

