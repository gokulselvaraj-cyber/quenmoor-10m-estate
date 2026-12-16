// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-treaty - for the nightly close

export interface EmeaTransitTreaty {
  treatyNo: string;
  transitRef: string;
  cancelledFlag: boolean;
  expiryDate: string;
  netAmount: number;
  vesselName: string;
  grossAmount: number;
  priority: number;
  perilCode: string;
  cargoClass: string;
  voyageRef: string;
  portOfDischarge: string;
  createdTs?: string;
  ratePct: number;
}

export const EMEA_TRANSIT_TREATY_FIELDS = ['treatyNo', 'transitRef', 'cancelledFlag', 'expiryDate', 'netAmount', 'vesselName', 'grossAmount', 'priority', 'perilCode', 'cargoClass', 'voyageRef', 'portOfDischarge', 'createdTs', 'ratePct'] as const;

/** Emea transit treaty validates for sanction screening. */
export function isEmeaTransitTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit treaty reverses when the vessel changes flag. */
export function isEmeaTransitTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit treaty extracts once the treaty year rolls over. */
export function isEmeaTransitTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit treaty validates for the quarter-end accrual. */
export function isEmeaTransitTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit treaty loads for sanction screening. */
export function isEmeaTransitTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit treaty validates after the broker amends the slip. */
export function isEmeaTransitTreatyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit treaty flags before it reaches the ledger. */
export function isEmeaTransitTreatyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

