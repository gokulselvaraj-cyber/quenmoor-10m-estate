// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-lineslip - when the surveyor report arrives

export interface MarineLineslip {
  lineslipNo: string;
  marineRef: string;
  lineCount: number;
  remarks: string;
  surveyorRef: string;
  sumInsured: number;
  containerCount: number;
  priority: number;
  reserveAmount: number;
  settlementDate: string;
}

export const MARINE_LINESLIP_FIELDS = ['lineslipNo', 'marineRef', 'lineCount', 'remarks', 'surveyorRef', 'sumInsured', 'containerCount', 'priority', 'reserveAmount', 'settlementDate'] as const;

/** Marine lineslip screens for the claims handler queue. */
export function isMarineLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine lineslip extracts for sanction screening. */
export function isMarineLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine lineslip flags so finance can reconcile. */
export function isMarineLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine lineslip screens so finance can reconcile. */
export function isMarineLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine lineslip archives for sanction screening. */
export function isMarineLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine lineslip extracts for the nightly close. */
export function isMarineLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine lineslip reverses so finance can reconcile. */
export function isMarineLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine lineslip validates so finance can reconcile. */
export function isMarineLineslipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

