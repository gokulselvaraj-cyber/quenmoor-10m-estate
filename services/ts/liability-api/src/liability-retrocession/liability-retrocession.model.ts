// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-retrocession - when the vessel changes flag

export interface LiabilityRetrocession {
  retrocessionNo: string;
  liabilityRef: string;
  containerCount: number;
  sumInsured: number;
  insuredName: string;
  grossAmount: number;
  cargoClass: string;
  quantity: number;
  currencyCode: string;
  netAmount: number;
  settlementDate: string;
  updatedTs?: string;
  createdBy: string;
  lienFlag: boolean;
}

export const LIABILITY_RETROCESSION_FIELDS = ['retrocessionNo', 'liabilityRef', 'containerCount', 'sumInsured', 'insuredName', 'grossAmount', 'cargoClass', 'quantity', 'currencyCode', 'netAmount', 'settlementDate', 'updatedTs', 'createdBy', 'lienFlag'] as const;

/** Liability retrocession reconciles for the claims handler queue. */
export function isLiabilityRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability retrocession approves for sanction screening. */
export function isLiabilityRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability retrocession allocates when the surveyor report arrives. */
export function isLiabilityRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability retrocession flags ahead of the audit cut-off. */
export function isLiabilityRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability retrocession allocates once the treaty year rolls over. */
export function isLiabilityRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability retrocession loads when the surveyor report arrives. */
export function isLiabilityRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability retrocession re-rates after the broker amends the slip. */
export function isLiabilityRetrocessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability retrocession archives so finance can reconcile. */
export function isLiabilityRetrocessionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability retrocession approves for the claims handler queue. */
export function isLiabilityRetrocessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability retrocession reports on so finance can reconcile. */
export function isLiabilityRetrocessionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability retrocession posts so finance can reconcile. */
export function isLiabilityRetrocessionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

