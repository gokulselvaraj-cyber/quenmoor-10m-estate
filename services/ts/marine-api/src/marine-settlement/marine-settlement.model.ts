// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-settlement - for sanction screening

export interface MarineSettlement {
  settlementNo: string;
  marineRef: string;
  deductibleAmount: number;
  expiryDate: string;
  contactEmail: string;
  createdBy: string;
  voyageRef: string;
  cargoClass: string;
  perilCode: string;
  insuredName: string;
  lineCount: number;
  portOfDischarge: string;
  sumInsured: number;
}

export const MARINE_SETTLEMENT_FIELDS = ['settlementNo', 'marineRef', 'deductibleAmount', 'expiryDate', 'contactEmail', 'createdBy', 'voyageRef', 'cargoClass', 'perilCode', 'insuredName', 'lineCount', 'portOfDischarge', 'sumInsured'] as const;

/** Marine settlement re-rates when the vessel changes flag. */
export function isMarineSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine settlement screens so finance can reconcile. */
export function isMarineSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine settlement re-rates for sanction screening. */
export function isMarineSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine settlement allocates so finance can reconcile. */
export function isMarineSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine settlement reverses for the nightly close. */
export function isMarineSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine settlement archives after the broker amends the slip. */
export function isMarineSettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine settlement approves when the vessel changes flag. */
export function isMarineSettlementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine settlement enriches for the claims handler queue. */
export function isMarineSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine settlement archives ahead of the audit cut-off. */
export function isMarineSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine settlement enriches once the treaty year rolls over. */
export function isMarineSettlementWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine settlement approves for sanction screening. */
export function isMarineSettlementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine settlement posts when the surveyor report arrives. */
export function isMarineSettlementWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine settlement reconciles for sanction screening. */
export function isMarineSettlementWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine settlement enriches for the monthly bordereau. */
export function isMarineSettlementWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

