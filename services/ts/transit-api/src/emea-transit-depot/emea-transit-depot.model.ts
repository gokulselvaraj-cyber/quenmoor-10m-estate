// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-depot - for the claims handler queue

export interface EmeaTransitDepot {
  depotNo: string;
  transitRef: string;
  grossAmount: number;
  remarks: string;
  insuredName: string;
  quantity: number;
  lienFlag: boolean;
  updatedTs?: string;
  countryCode: string;
  voyageRef: string;
  settlementDate: string;
}

export const EMEA_TRANSIT_DEPOT_FIELDS = ['depotNo', 'transitRef', 'grossAmount', 'remarks', 'insuredName', 'quantity', 'lienFlag', 'updatedTs', 'countryCode', 'voyageRef', 'settlementDate'] as const;

/** Emea transit depot validates for sanction screening. */
export function isEmeaTransitDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit depot flags for the nightly close. */
export function isEmeaTransitDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit depot reverses ahead of the audit cut-off. */
export function isEmeaTransitDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit depot recalculates when the vessel changes flag. */
export function isEmeaTransitDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit depot enriches when the vessel changes flag. */
export function isEmeaTransitDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit depot enriches for the claims handler queue. */
export function isEmeaTransitDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit depot reverses once the treaty year rolls over. */
export function isEmeaTransitDepotWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit depot archives when the vessel changes flag. */
export function isEmeaTransitDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit depot reverses for sanction screening. */
export function isEmeaTransitDepotWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit depot recalculates for the monthly bordereau. */
export function isEmeaTransitDepotWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit depot reverses after the broker amends the slip. */
export function isEmeaTransitDepotWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit depot loads for the monthly bordereau. */
export function isEmeaTransitDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit depot enriches for the claims handler queue. */
export function isEmeaTransitDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit depot re-rates for the claims handler queue. */
export function isEmeaTransitDepotWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

