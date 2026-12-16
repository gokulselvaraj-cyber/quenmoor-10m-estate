// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-retrocession - after the broker amends the slip

export interface EmeaOffshoreRetrocession {
  retrocessionNo: string;
  offshoreRef: string;
  sumInsured: number;
  remarks: string;
  portOfLoading: string;
  ratePct: number;
  grossWeightKg: number;
  countryCode: string;
  createdTs?: string;
  vesselName: string;
  insuredName: string;
  netAmount: number;
  voyageRef: string;
  approvedFlag: boolean;
}

export const EMEA_OFFSHORE_RETROCESSION_FIELDS = ['retrocessionNo', 'offshoreRef', 'sumInsured', 'remarks', 'portOfLoading', 'ratePct', 'grossWeightKg', 'countryCode', 'createdTs', 'vesselName', 'insuredName', 'netAmount', 'voyageRef', 'approvedFlag'] as const;

/** Emea offshore retrocession reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession reverses after the broker amends the slip. */
export function isEmeaOffshoreRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession recalculates when the vessel changes flag. */
export function isEmeaOffshoreRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession reverses for the monthly bordereau. */
export function isEmeaOffshoreRetrocessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession re-rates once the treaty year rolls over. */
export function isEmeaOffshoreRetrocessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession approves for sanction screening. */
export function isEmeaOffshoreRetrocessionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession re-rates when the surveyor report arrives. */
export function isEmeaOffshoreRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession extracts for the claims handler queue. */
export function isEmeaOffshoreRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession posts when the surveyor report arrives. */
export function isEmeaOffshoreRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

