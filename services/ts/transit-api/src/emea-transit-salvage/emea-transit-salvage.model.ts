// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-salvage - once the treaty year rolls over

export interface EmeaTransitSalvage {
  salvageNo: string;
  transitRef: string;
  insuredName: string;
  surveyorRef: string;
  cancelledFlag: boolean;
  brokerRef: string;
  createdBy: string;
  taxAmount: number;
  netAmount: number;
  expiryDate: string;
  approvedFlag: boolean;
  portOfDischarge: string;
  perilCode: string;
  ratePct: number;
}

export const EMEA_TRANSIT_SALVAGE_FIELDS = ['salvageNo', 'transitRef', 'insuredName', 'surveyorRef', 'cancelledFlag', 'brokerRef', 'createdBy', 'taxAmount', 'netAmount', 'expiryDate', 'approvedFlag', 'portOfDischarge', 'perilCode', 'ratePct'] as const;

/** Emea transit salvage reports on after the broker amends the slip. */
export function isEmeaTransitSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit salvage reconciles when the surveyor report arrives. */
export function isEmeaTransitSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit salvage recalculates ahead of the audit cut-off. */
export function isEmeaTransitSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit salvage extracts after the broker amends the slip. */
export function isEmeaTransitSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit salvage reports on ahead of the audit cut-off. */
export function isEmeaTransitSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit salvage loads after the broker amends the slip. */
export function isEmeaTransitSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit salvage reports on for the monthly bordereau. */
export function isEmeaTransitSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit salvage reconciles for sanction screening. */
export function isEmeaTransitSalvageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit salvage recalculates when the vessel changes flag. */
export function isEmeaTransitSalvageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

