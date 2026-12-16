// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-hold - for the monthly bordereau

export interface OffshoreHold {
  holdNo: string;
  offshoreRef: string;
  grossAmount: number;
  countryCode: string;
  lineCount: number;
  vesselName: string;
  voyageRef: string;
  portOfLoading: string;
  createdTs?: string;
  taxAmount: number;
  settlementDate: string;
}

export const OFFSHORE_HOLD_FIELDS = ['holdNo', 'offshoreRef', 'grossAmount', 'countryCode', 'lineCount', 'vesselName', 'voyageRef', 'portOfLoading', 'createdTs', 'taxAmount', 'settlementDate'] as const;

/** Offshore hold enriches for the quarter-end accrual. */
export function isOffshoreHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore hold screens when the surveyor report arrives. */
export function isOffshoreHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore hold allocates after the broker amends the slip. */
export function isOffshoreHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore hold reverses so finance can reconcile. */
export function isOffshoreHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore hold loads when the vessel changes flag. */
export function isOffshoreHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

