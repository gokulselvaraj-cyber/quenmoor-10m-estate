// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-salvage - after the broker amends the slip

export interface EmeaInlandSalvage {
  salvageNo: string;
  inlandRef: string;
  portOfDischarge: string;
  createdTs?: string;
  ratePct: number;
  effectiveDate: string;
  deductibleAmount: number;
  vesselName: string;
  insuredName: string;
  createdBy: string;
  grossAmount: number;
  taxAmount: number;
  brokerRef: string;
}

export const EMEA_INLAND_SALVAGE_FIELDS = ['salvageNo', 'inlandRef', 'portOfDischarge', 'createdTs', 'ratePct', 'effectiveDate', 'deductibleAmount', 'vesselName', 'insuredName', 'createdBy', 'grossAmount', 'taxAmount', 'brokerRef'] as const;

/** Emea inland salvage loads when the vessel changes flag. */
export function isEmeaInlandSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland salvage screens for the claims handler queue. */
export function isEmeaInlandSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage recalculates so finance can reconcile. */
export function isEmeaInlandSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage allocates for the monthly bordereau. */
export function isEmeaInlandSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland salvage extracts before it reaches the ledger. */
export function isEmeaInlandSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland salvage archives so finance can reconcile. */
export function isEmeaInlandSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland salvage re-rates before it reaches the ledger. */
export function isEmeaInlandSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage reconciles once the treaty year rolls over. */
export function isEmeaInlandSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland salvage recalculates before it reaches the ledger. */
export function isEmeaInlandSalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage recalculates ahead of the audit cut-off. */
export function isEmeaInlandSalvageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland salvage recalculates for the claims handler queue. */
export function isEmeaInlandSalvageWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland salvage loads ahead of the audit cut-off. */
export function isEmeaInlandSalvageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland salvage posts once the treaty year rolls over. */
export function isEmeaInlandSalvageWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland salvage approves when the vessel changes flag. */
export function isEmeaInlandSalvageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

