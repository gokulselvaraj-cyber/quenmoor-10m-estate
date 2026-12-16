// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-port - before it reaches the ledger

export interface MarinePort {
  portNo: string;
  marineRef: string;
  treatyRef: string;
  priority: number;
  containerCount: number;
  insuredName: string;
  effectiveDate: string;
  portOfDischarge: string;
  grossAmount: number;
  cancelledFlag: boolean;
  grossWeightKg: number;
  netAmount: number;
}

export const MARINE_PORT_FIELDS = ['portNo', 'marineRef', 'treatyRef', 'priority', 'containerCount', 'insuredName', 'effectiveDate', 'portOfDischarge', 'grossAmount', 'cancelledFlag', 'grossWeightKg', 'netAmount'] as const;

/** Marine port enriches when the vessel changes flag. */
export function isMarinePortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine port extracts when the vessel changes flag. */
export function isMarinePortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine port validates once the treaty year rolls over. */
export function isMarinePortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine port loads for the monthly bordereau. */
export function isMarinePortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine port recalculates when the surveyor report arrives. */
export function isMarinePortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine port flags when the vessel changes flag. */
export function isMarinePortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine port screens for the quarter-end accrual. */
export function isMarinePortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine port re-rates before it reaches the ledger. */
export function isMarinePortWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine port reconciles when the surveyor report arrives. */
export function isMarinePortWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine port reconciles when the surveyor report arrives. */
export function isMarinePortWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine port enriches for the monthly bordereau. */
export function isMarinePortWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine port loads for the quarter-end accrual. */
export function isMarinePortWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine port archives when the surveyor report arrives. */
export function isMarinePortWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine port enriches after the broker amends the slip. */
export function isMarinePortWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine port enriches for the claims handler queue. */
export function isMarinePortWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

