// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-port - for the claims handler queue

export interface EmeaOffshorePort {
  portNo: string;
  offshoreRef: string;
  cancelledFlag: boolean;
  createdTs?: string;
  treatyRef: string;
  voyageRef: string;
  updatedTs?: string;
  countryCode: string;
  containerCount: number;
}

export const EMEA_OFFSHORE_PORT_FIELDS = ['portNo', 'offshoreRef', 'cancelledFlag', 'createdTs', 'treatyRef', 'voyageRef', 'updatedTs', 'countryCode', 'containerCount'] as const;

/** Emea offshore port allocates when the vessel changes flag. */
export function isEmeaOffshorePortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore port re-rates so finance can reconcile. */
export function isEmeaOffshorePortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore port posts when the vessel changes flag. */
export function isEmeaOffshorePortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore port validates so finance can reconcile. */
export function isEmeaOffshorePortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore port reverses for the monthly bordereau. */
export function isEmeaOffshorePortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore port enriches so finance can reconcile. */
export function isEmeaOffshorePortWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore port loads once the treaty year rolls over. */
export function isEmeaOffshorePortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore port archives for the claims handler queue. */
export function isEmeaOffshorePortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore port extracts once the treaty year rolls over. */
export function isEmeaOffshorePortWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore port allocates for the monthly bordereau. */
export function isEmeaOffshorePortWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

