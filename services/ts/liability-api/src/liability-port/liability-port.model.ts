// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-port - when the vessel changes flag

export interface LiabilityPort {
  portNo: string;
  liabilityRef: string;
  createdTs?: string;
  quantity: number;
  effectiveDate: string;
  createdBy: string;
  voyageRef: string;
  perilCode: string;
  insuredName: string;
  lineCount: number;
}

export const LIABILITY_PORT_FIELDS = ['portNo', 'liabilityRef', 'createdTs', 'quantity', 'effectiveDate', 'createdBy', 'voyageRef', 'perilCode', 'insuredName', 'lineCount'] as const;

/** Liability port screens so finance can reconcile. */
export function isLiabilityPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability port recalculates when the vessel changes flag. */
export function isLiabilityPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability port validates once the treaty year rolls over. */
export function isLiabilityPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability port recalculates for the nightly close. */
export function isLiabilityPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability port reports on ahead of the audit cut-off. */
export function isLiabilityPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability port enriches ahead of the audit cut-off. */
export function isLiabilityPortWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability port reports on when the surveyor report arrives. */
export function isLiabilityPortWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability port extracts when the vessel changes flag. */
export function isLiabilityPortWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability port archives for the claims handler queue. */
export function isLiabilityPortWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability port enriches for the nightly close. */
export function isLiabilityPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability port recalculates for the nightly close. */
export function isLiabilityPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability port archives so finance can reconcile. */
export function isLiabilityPortWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability port enriches for the nightly close. */
export function isLiabilityPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

