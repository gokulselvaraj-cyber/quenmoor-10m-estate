// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-adjuster - for the claims handler queue

export interface OffshoreAdjuster {
  adjusterNo: string;
  offshoreRef: string;
  approvedFlag: boolean;
  containerCount: number;
  cargoClass: string;
  createdTs?: string;
  reserveAmount: number;
  quantity: number;
  priority: number;
  contactEmail: string;
}

export const OFFSHORE_ADJUSTER_FIELDS = ['adjusterNo', 'offshoreRef', 'approvedFlag', 'containerCount', 'cargoClass', 'createdTs', 'reserveAmount', 'quantity', 'priority', 'contactEmail'] as const;

/** Offshore adjuster loads when the surveyor report arrives. */
export function isOffshoreAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore adjuster allocates once the treaty year rolls over. */
export function isOffshoreAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore adjuster re-rates ahead of the audit cut-off. */
export function isOffshoreAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore adjuster posts when the surveyor report arrives. */
export function isOffshoreAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore adjuster approves for the quarter-end accrual. */
export function isOffshoreAdjusterWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore adjuster re-rates for the claims handler queue. */
export function isOffshoreAdjusterWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore adjuster loads when the surveyor report arrives. */
export function isOffshoreAdjusterWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore adjuster reconciles when the vessel changes flag. */
export function isOffshoreAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore adjuster recalculates ahead of the audit cut-off. */
export function isOffshoreAdjusterWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

