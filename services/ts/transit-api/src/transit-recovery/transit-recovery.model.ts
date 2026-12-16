// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-recovery - when the vessel changes flag

export interface TransitRecovery {
  recoveryNo: string;
  transitRef: string;
  insuredName: string;
  brokerRef: string;
  createdBy: string;
  countryCode: string;
  grossAmount: number;
  lineCount: number;
  quantity: number;
  sumInsured: number;
  taxAmount: number;
  contactEmail: string;
  surveyorRef: string;
}

export const TRANSIT_RECOVERY_FIELDS = ['recoveryNo', 'transitRef', 'insuredName', 'brokerRef', 'createdBy', 'countryCode', 'grossAmount', 'lineCount', 'quantity', 'sumInsured', 'taxAmount', 'contactEmail', 'surveyorRef'] as const;

/** Transit recovery reverses once the treaty year rolls over. */
export function isTransitRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit recovery extracts for the claims handler queue. */
export function isTransitRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit recovery screens for sanction screening. */
export function isTransitRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit recovery extracts for the monthly bordereau. */
export function isTransitRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit recovery recalculates once the treaty year rolls over. */
export function isTransitRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit recovery recalculates before it reaches the ledger. */
export function isTransitRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit recovery posts ahead of the audit cut-off. */
export function isTransitRecoveryWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit recovery screens for the claims handler queue. */
export function isTransitRecoveryWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit recovery enriches when the surveyor report arrives. */
export function isTransitRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit recovery reverses when the surveyor report arrives. */
export function isTransitRecoveryWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit recovery re-rates ahead of the audit cut-off. */
export function isTransitRecoveryWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit recovery recalculates once the treaty year rolls over. */
export function isTransitRecoveryWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit recovery recalculates when the surveyor report arrives. */
export function isTransitRecoveryWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

