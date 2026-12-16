// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-lineslip - when the surveyor report arrives

export interface EmeaProjectLineslip {
  lineslipNo: string;
  projectRef: string;
  brokerRef: string;
  containerCount: number;
  updatedTs?: string;
  reserveAmount: number;
  approvedFlag: boolean;
  createdBy: string;
  countryCode: string;
  currencyCode: string;
}

export const EMEA_PROJECT_LINESLIP_FIELDS = ['lineslipNo', 'projectRef', 'brokerRef', 'containerCount', 'updatedTs', 'reserveAmount', 'approvedFlag', 'createdBy', 'countryCode', 'currencyCode'] as const;

/** Emea project lineslip reports on before it reaches the ledger. */
export function isEmeaProjectLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip reports on for the claims handler queue. */
export function isEmeaProjectLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project lineslip re-rates once the treaty year rolls over. */
export function isEmeaProjectLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project lineslip screens after the broker amends the slip. */
export function isEmeaProjectLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project lineslip validates after the broker amends the slip. */
export function isEmeaProjectLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project lineslip re-rates so finance can reconcile. */
export function isEmeaProjectLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip allocates for the nightly close. */
export function isEmeaProjectLineslipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip re-rates for the quarter-end accrual. */
export function isEmeaProjectLineslipWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip loads for the claims handler queue. */
export function isEmeaProjectLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

