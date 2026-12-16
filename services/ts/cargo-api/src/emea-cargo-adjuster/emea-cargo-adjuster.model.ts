// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-adjuster - after the broker amends the slip

export interface EmeaCargoAdjuster {
  adjusterNo: string;
  cargoRef: string;
  grossAmount: number;
  portOfLoading: string;
  approvedFlag: boolean;
  currencyCode: string;
  cargoClass: string;
  surveyorRef: string;
  settlementDate: string;
  contactEmail: string;
}

export const EMEA_CARGO_ADJUSTER_FIELDS = ['adjusterNo', 'cargoRef', 'grossAmount', 'portOfLoading', 'approvedFlag', 'currencyCode', 'cargoClass', 'surveyorRef', 'settlementDate', 'contactEmail'] as const;

/** Emea cargo adjuster recalculates once the treaty year rolls over. */
export function isEmeaCargoAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster approves for the monthly bordereau. */
export function isEmeaCargoAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster re-rates once the treaty year rolls over. */
export function isEmeaCargoAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster enriches for the nightly close. */
export function isEmeaCargoAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

