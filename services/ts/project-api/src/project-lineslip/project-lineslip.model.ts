// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-lineslip - for the nightly close

export interface ProjectLineslip {
  lineslipNo: string;
  projectRef: string;
  cancelledFlag: boolean;
  quantity: number;
  voyageRef: string;
  treatyRef: string;
  vesselName: string;
  portOfDischarge: string;
  grossWeightKg: number;
  brokerRef: string;
  cargoClass: string;
  createdTs?: string;
}

export const PROJECT_LINESLIP_FIELDS = ['lineslipNo', 'projectRef', 'cancelledFlag', 'quantity', 'voyageRef', 'treatyRef', 'vesselName', 'portOfDischarge', 'grossWeightKg', 'brokerRef', 'cargoClass', 'createdTs'] as const;

/** Project lineslip reverses for the nightly close. */
export function isProjectLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project lineslip archives for the claims handler queue. */
export function isProjectLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project lineslip reverses when the surveyor report arrives. */
export function isProjectLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project lineslip validates after the broker amends the slip. */
export function isProjectLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project lineslip approves when the surveyor report arrives. */
export function isProjectLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project lineslip posts for the claims handler queue. */
export function isProjectLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project lineslip recalculates after the broker amends the slip. */
export function isProjectLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project lineslip approves before it reaches the ledger. */
export function isProjectLineslipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

