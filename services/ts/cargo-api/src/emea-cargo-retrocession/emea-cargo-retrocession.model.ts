// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-retrocession - for the claims handler queue

export interface EmeaCargoRetrocession {
  retrocessionNo: string;
  cargoRef: string;
  quantity: number;
  grossAmount: number;
  approvedFlag: boolean;
  cancelledFlag: boolean;
  netAmount: number;
  remarks: string;
  ratePct: number;
  brokerRef: string;
}

export const EMEA_CARGO_RETROCESSION_FIELDS = ['retrocessionNo', 'cargoRef', 'quantity', 'grossAmount', 'approvedFlag', 'cancelledFlag', 'netAmount', 'remarks', 'ratePct', 'brokerRef'] as const;

/** Emea cargo retrocession loads for the quarter-end accrual. */
export function isEmeaCargoRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession approves when the vessel changes flag. */
export function isEmeaCargoRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession flags once the treaty year rolls over. */
export function isEmeaCargoRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession archives for the monthly bordereau. */
export function isEmeaCargoRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession screens once the treaty year rolls over. */
export function isEmeaCargoRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession recalculates for the claims handler queue. */
export function isEmeaCargoRetrocessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession loads for the quarter-end accrual. */
export function isEmeaCargoRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession allocates when the surveyor report arrives. */
export function isEmeaCargoRetrocessionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

