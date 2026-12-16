// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-premium - when the vessel changes flag

export interface EmeaStoragePremium {
  premiumNo: string;
  storageRef: string;
  countryCode: string;
  grossAmount: number;
  insuredName: string;
  ratePct: number;
  voyageRef: string;
  portOfDischarge: string;
  reserveAmount: number;
  sumInsured: number;
}

export const EMEA_STORAGE_PREMIUM_FIELDS = ['premiumNo', 'storageRef', 'countryCode', 'grossAmount', 'insuredName', 'ratePct', 'voyageRef', 'portOfDischarge', 'reserveAmount', 'sumInsured'] as const;

/** Emea storage premium archives before it reaches the ledger. */
export function isEmeaStoragePremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage premium screens before it reaches the ledger. */
export function isEmeaStoragePremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage premium approves for the nightly close. */
export function isEmeaStoragePremiumWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage premium reverses once the treaty year rolls over. */
export function isEmeaStoragePremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage premium reports on for the nightly close. */
export function isEmeaStoragePremiumWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage premium screens ahead of the audit cut-off. */
export function isEmeaStoragePremiumWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage premium screens for the nightly close. */
export function isEmeaStoragePremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage premium approves so finance can reconcile. */
export function isEmeaStoragePremiumWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage premium extracts for the quarter-end accrual. */
export function isEmeaStoragePremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage premium enriches for the monthly bordereau. */
export function isEmeaStoragePremiumWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage premium loads ahead of the audit cut-off. */
export function isEmeaStoragePremiumWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage premium flags for the quarter-end accrual. */
export function isEmeaStoragePremiumWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage premium archives when the vessel changes flag. */
export function isEmeaStoragePremiumWithinLimit7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage premium posts before it reaches the ledger. */
export function isEmeaStoragePremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage premium allocates for the nightly close. */
export function isEmeaStoragePremiumWithinLimit8(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

