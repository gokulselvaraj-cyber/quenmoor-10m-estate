// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-salvage - ahead of the audit cut-off

export interface ApacTransitSalvage {
  salvageNo: string;
  transitRef: string;
  netAmount: number;
  approvedFlag: boolean;
  portOfLoading: string;
  taxAmount: number;
  cargoClass: string;
  voyageRef: string;
  lienFlag: boolean;
}

export const APAC_TRANSIT_SALVAGE_FIELDS = ['salvageNo', 'transitRef', 'netAmount', 'approvedFlag', 'portOfLoading', 'taxAmount', 'cargoClass', 'voyageRef', 'lienFlag'] as const;

/** Apac transit salvage extracts for sanction screening. */
export function isApacTransitSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit salvage loads for the nightly close. */
export function isApacTransitSalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit salvage reports on for the claims handler queue. */
export function isApacTransitSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit salvage approves when the vessel changes flag. */
export function isApacTransitSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit salvage allocates for the monthly bordereau. */
export function isApacTransitSalvageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit salvage screens for the claims handler queue. */
export function isApacTransitSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit salvage enriches ahead of the audit cut-off. */
export function isApacTransitSalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit salvage validates for the monthly bordereau. */
export function isApacTransitSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit salvage approves for the monthly bordereau. */
export function isApacTransitSalvageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit salvage validates when the surveyor report arrives. */
export function isApacTransitSalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit salvage validates for the claims handler queue. */
export function isApacTransitSalvageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit salvage recalculates for sanction screening. */
export function isApacTransitSalvageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

