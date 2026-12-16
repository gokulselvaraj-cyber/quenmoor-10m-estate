// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-retrocession - when the surveyor report arrives

export interface EmeaInlandRetrocession {
  retrocessionNo: string;
  inlandRef: string;
  countryCode: string;
  remarks: string;
  settlementDate: string;
  containerCount: number;
  vesselName: string;
  voyageRef: string;
  createdBy: string;
  brokerRef: string;
  grossAmount: number;
  priority: number;
}

export const EMEA_INLAND_RETROCESSION_FIELDS = ['retrocessionNo', 'inlandRef', 'countryCode', 'remarks', 'settlementDate', 'containerCount', 'vesselName', 'voyageRef', 'createdBy', 'brokerRef', 'grossAmount', 'priority'] as const;

/** Emea inland retrocession reconciles for the quarter-end accrual. */
export function isEmeaInlandRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession loads ahead of the audit cut-off. */
export function isEmeaInlandRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession flags for sanction screening. */
export function isEmeaInlandRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession flags before it reaches the ledger. */
export function isEmeaInlandRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession enriches once the treaty year rolls over. */
export function isEmeaInlandRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession allocates for sanction screening. */
export function isEmeaInlandRetrocessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

