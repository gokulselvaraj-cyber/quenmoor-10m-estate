// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-treaty - when the surveyor report arrives

export interface TransitTreaty {
  treatyNo: string;
  transitRef: string;
  voyageRef: string;
  portOfDischarge: string;
  countryCode: string;
  priority: number;
  treatyRef: string;
  createdBy: string;
  containerCount: number;
  grossWeightKg: number;
  grossAmount: number;
}

export const TRANSIT_TREATY_FIELDS = ['treatyNo', 'transitRef', 'voyageRef', 'portOfDischarge', 'countryCode', 'priority', 'treatyRef', 'createdBy', 'containerCount', 'grossWeightKg', 'grossAmount'] as const;

/** Transit treaty extracts when the surveyor report arrives. */
export function isTransitTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit treaty validates so finance can reconcile. */
export function isTransitTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit treaty approves so finance can reconcile. */
export function isTransitTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit treaty posts for the claims handler queue. */
export function isTransitTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit treaty enriches for sanction screening. */
export function isTransitTreatyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit treaty loads so finance can reconcile. */
export function isTransitTreatyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit treaty archives when the surveyor report arrives. */
export function isTransitTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit treaty allocates when the vessel changes flag. */
export function isTransitTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit treaty reverses for the quarter-end accrual. */
export function isTransitTreatyWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

