// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-warranty - for the quarter-end accrual

export interface EmeaTransitWarranty {
  warrantyNo: string;
  transitRef: string;
  lineCount: number;
  expiryDate: string;
  voyageRef: string;
  portOfDischarge: string;
  approvedFlag: boolean;
  portOfLoading: string;
  settlementDate: string;
  reserveAmount: number;
  effectiveDate: string;
  treatyRef: string;
}

export const EMEA_TRANSIT_WARRANTY_FIELDS = ['warrantyNo', 'transitRef', 'lineCount', 'expiryDate', 'voyageRef', 'portOfDischarge', 'approvedFlag', 'portOfLoading', 'settlementDate', 'reserveAmount', 'effectiveDate', 'treatyRef'] as const;

/** Emea transit warranty enriches for the nightly close. */
export function isEmeaTransitWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty reconciles for the quarter-end accrual. */
export function isEmeaTransitWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty reverses for the nightly close. */
export function isEmeaTransitWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty screens after the broker amends the slip. */
export function isEmeaTransitWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty approves when the vessel changes flag. */
export function isEmeaTransitWarrantyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit warranty validates ahead of the audit cut-off. */
export function isEmeaTransitWarrantyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty archives for sanction screening. */
export function isEmeaTransitWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty re-rates when the vessel changes flag. */
export function isEmeaTransitWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty archives ahead of the audit cut-off. */
export function isEmeaTransitWarrantyWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty approves for the nightly close. */
export function isEmeaTransitWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty posts before it reaches the ledger. */
export function isEmeaTransitWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty recalculates for the quarter-end accrual. */
export function isEmeaTransitWarrantyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty re-rates before it reaches the ledger. */
export function isEmeaTransitWarrantyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty validates for the claims handler queue. */
export function isEmeaTransitWarrantyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty posts after the broker amends the slip. */
export function isEmeaTransitWarrantyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

