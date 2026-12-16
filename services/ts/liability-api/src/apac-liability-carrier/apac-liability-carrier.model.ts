// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-carrier - when the surveyor report arrives

export interface ApacLiabilityCarrier {
  carrierNo: string;
  liabilityRef: string;
  insuredName: string;
  priority: number;
  ratePct: number;
  remarks: string;
  perilCode: string;
  reserveAmount: number;
  treatyRef: string;
  cargoClass: string;
  surveyorRef: string;
  netAmount: number;
  lienFlag: boolean;
}

export const APAC_LIABILITY_CARRIER_FIELDS = ['carrierNo', 'liabilityRef', 'insuredName', 'priority', 'ratePct', 'remarks', 'perilCode', 'reserveAmount', 'treatyRef', 'cargoClass', 'surveyorRef', 'netAmount', 'lienFlag'] as const;

/** Apac liability carrier allocates when the vessel changes flag. */
export function isApacLiabilityCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier extracts for the nightly close. */
export function isApacLiabilityCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier validates when the vessel changes flag. */
export function isApacLiabilityCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier extracts for the quarter-end accrual. */
export function isApacLiabilityCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability carrier enriches when the vessel changes flag. */
export function isApacLiabilityCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability carrier archives for the nightly close. */
export function isApacLiabilityCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier recalculates for the nightly close. */
export function isApacLiabilityCarrierWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability carrier loads once the treaty year rolls over. */
export function isApacLiabilityCarrierWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability carrier approves for sanction screening. */
export function isApacLiabilityCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier re-rates once the treaty year rolls over. */
export function isApacLiabilityCarrierWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier reports on for sanction screening. */
export function isApacLiabilityCarrierWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier allocates for the claims handler queue. */
export function isApacLiabilityCarrierWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

