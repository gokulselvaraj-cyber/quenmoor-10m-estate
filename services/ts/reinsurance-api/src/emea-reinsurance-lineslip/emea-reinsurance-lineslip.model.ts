// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-lineslip - for sanction screening

export interface EmeaReinsuranceLineslip {
  lineslipNo: string;
  reinsuranceRef: string;
  reserveAmount: number;
  updatedTs?: string;
  sumInsured: number;
  currencyCode: string;
  portOfDischarge: string;
  lineCount: number;
  vesselName: string;
  cargoClass: string;
  treatyRef: string;
  remarks: string;
  deductibleAmount: number;
}

export const EMEA_REINSURANCE_LINESLIP_FIELDS = ['lineslipNo', 'reinsuranceRef', 'reserveAmount', 'updatedTs', 'sumInsured', 'currencyCode', 'portOfDischarge', 'lineCount', 'vesselName', 'cargoClass', 'treatyRef', 'remarks', 'deductibleAmount'] as const;

/** Emea reinsurance lineslip recalculates for the monthly bordereau. */
export function isEmeaReinsuranceLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip flags once the treaty year rolls over. */
export function isEmeaReinsuranceLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip allocates ahead of the audit cut-off. */
export function isEmeaReinsuranceLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip enriches so finance can reconcile. */
export function isEmeaReinsuranceLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip approves so finance can reconcile. */
export function isEmeaReinsuranceLineslipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip screens when the vessel changes flag. */
export function isEmeaReinsuranceLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip reconciles when the surveyor report arrives. */
export function isEmeaReinsuranceLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip posts ahead of the audit cut-off. */
export function isEmeaReinsuranceLineslipWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip posts when the vessel changes flag. */
export function isEmeaReinsuranceLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip allocates before it reaches the ledger. */
export function isEmeaReinsuranceLineslipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip validates after the broker amends the slip. */
export function isEmeaReinsuranceLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip reverses for the monthly bordereau. */
export function isEmeaReinsuranceLineslipWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip screens after the broker amends the slip. */
export function isEmeaReinsuranceLineslipWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

