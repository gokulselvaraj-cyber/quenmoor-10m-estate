// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-cession - once the treaty year rolls over

export interface ApacLiabilityCession {
  cessionNo: string;
  liabilityRef: string;
  remarks: string;
  lineCount: number;
  perilCode: string;
  netAmount: number;
  portOfDischarge: string;
  reserveAmount: number;
  sumInsured: number;
  brokerRef: string;
  settlementDate: string;
  countryCode: string;
  deductibleAmount: number;
  currencyCode: string;
}

export const APAC_LIABILITY_CESSION_FIELDS = ['cessionNo', 'liabilityRef', 'remarks', 'lineCount', 'perilCode', 'netAmount', 'portOfDischarge', 'reserveAmount', 'sumInsured', 'brokerRef', 'settlementDate', 'countryCode', 'deductibleAmount', 'currencyCode'] as const;

/** Apac liability cession reports on so finance can reconcile. */
export function isApacLiabilityCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability cession flags for the claims handler queue. */
export function isApacLiabilityCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession re-rates once the treaty year rolls over. */
export function isApacLiabilityCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability cession allocates for the claims handler queue. */
export function isApacLiabilityCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession reverses after the broker amends the slip. */
export function isApacLiabilityCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession approves after the broker amends the slip. */
export function isApacLiabilityCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession approves ahead of the audit cut-off. */
export function isApacLiabilityCessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability cession approves after the broker amends the slip. */
export function isApacLiabilityCessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession approves for the nightly close. */
export function isApacLiabilityCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession screens when the vessel changes flag. */
export function isApacLiabilityCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession screens after the broker amends the slip. */
export function isApacLiabilityCessionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession screens for the claims handler queue. */
export function isApacLiabilityCessionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

