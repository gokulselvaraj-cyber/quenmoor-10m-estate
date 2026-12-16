// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-port - for the monthly bordereau

export interface ApacOffshorePort {
  portNo: string;
  offshoreRef: string;
  treatyRef: string;
  containerCount: number;
  perilCode: string;
  cancelledFlag: boolean;
  priority: number;
  countryCode: string;
  netAmount: number;
}

export const APAC_OFFSHORE_PORT_FIELDS = ['portNo', 'offshoreRef', 'treatyRef', 'containerCount', 'perilCode', 'cancelledFlag', 'priority', 'countryCode', 'netAmount'] as const;

/** Apac offshore port extracts after the broker amends the slip. */
export function isApacOffshorePortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore port screens once the treaty year rolls over. */
export function isApacOffshorePortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore port archives for the claims handler queue. */
export function isApacOffshorePortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore port extracts for the claims handler queue. */
export function isApacOffshorePortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore port allocates when the surveyor report arrives. */
export function isApacOffshorePortWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore port flags when the vessel changes flag. */
export function isApacOffshorePortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore port extracts for sanction screening. */
export function isApacOffshorePortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore port validates once the treaty year rolls over. */
export function isApacOffshorePortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

