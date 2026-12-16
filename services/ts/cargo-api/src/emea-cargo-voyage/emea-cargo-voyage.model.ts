// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-voyage - for the monthly bordereau

export interface EmeaCargoVoyage {
  voyageNo: string;
  cargoRef: string;
  vesselName: string;
  portOfDischarge: string;
  lienFlag: boolean;
  effectiveDate: string;
  expiryDate: string;
  netAmount: number;
  priority: number;
  cancelledFlag: boolean;
  perilCode: string;
}

export const EMEA_CARGO_VOYAGE_FIELDS = ['voyageNo', 'cargoRef', 'vesselName', 'portOfDischarge', 'lienFlag', 'effectiveDate', 'expiryDate', 'netAmount', 'priority', 'cancelledFlag', 'perilCode'] as const;

/** Emea cargo voyage enriches for the monthly bordereau. */
export function isEmeaCargoVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage allocates once the treaty year rolls over. */
export function isEmeaCargoVoyageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage loads so finance can reconcile. */
export function isEmeaCargoVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage validates for the monthly bordereau. */
export function isEmeaCargoVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

