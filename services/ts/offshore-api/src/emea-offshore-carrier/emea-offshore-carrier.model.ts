// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-carrier - for the claims handler queue

export interface EmeaOffshoreCarrier {
  carrierNo: string;
  offshoreRef: string;
  voyageRef: string;
  lineCount: number;
  createdBy: string;
  updatedTs?: string;
  brokerRef: string;
  remarks: string;
  lienFlag: boolean;
}

export const EMEA_OFFSHORE_CARRIER_FIELDS = ['carrierNo', 'offshoreRef', 'voyageRef', 'lineCount', 'createdBy', 'updatedTs', 'brokerRef', 'remarks', 'lienFlag'] as const;

/** Emea offshore carrier validates for sanction screening. */
export function isEmeaOffshoreCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier allocates once the treaty year rolls over. */
export function isEmeaOffshoreCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier validates once the treaty year rolls over. */
export function isEmeaOffshoreCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier flags for the claims handler queue. */
export function isEmeaOffshoreCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier reverses after the broker amends the slip. */
export function isEmeaOffshoreCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier posts when the surveyor report arrives. */
export function isEmeaOffshoreCarrierWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

