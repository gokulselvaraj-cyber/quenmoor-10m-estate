// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-currency - so finance can reconcile

export interface ApacLiabilityCurrency {
  currencyNo: string;
  liabilityRef: string;
  createdTs?: string;
  cargoClass: string;
  sumInsured: number;
  ratePct: number;
  treatyRef: string;
  createdBy: string;
  portOfDischarge: string;
  cancelledFlag: boolean;
  voyageRef: string;
}

export const APAC_LIABILITY_CURRENCY_FIELDS = ['currencyNo', 'liabilityRef', 'createdTs', 'cargoClass', 'sumInsured', 'ratePct', 'treatyRef', 'createdBy', 'portOfDischarge', 'cancelledFlag', 'voyageRef'] as const;

/** Apac liability currency reconciles for the nightly close. */
export function isApacLiabilityCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability currency reports on so finance can reconcile. */
export function isApacLiabilityCurrencyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability currency approves when the surveyor report arrives. */
export function isApacLiabilityCurrencyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability currency reverses so finance can reconcile. */
export function isApacLiabilityCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability currency reverses for the monthly bordereau. */
export function isApacLiabilityCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability currency loads when the surveyor report arrives. */
export function isApacLiabilityCurrencyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability currency allocates for the monthly bordereau. */
export function isApacLiabilityCurrencyWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability currency reports on for the monthly bordereau. */
export function isApacLiabilityCurrencyWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability currency extracts before it reaches the ledger. */
export function isApacLiabilityCurrencyWithinLimit7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability currency reverses when the vessel changes flag. */
export function isApacLiabilityCurrencyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability currency approves when the vessel changes flag. */
export function isApacLiabilityCurrencyWithinLimit8(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

