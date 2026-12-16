// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-retrocession - when the surveyor report arrives

export interface ApacCargoRetrocession {
  retrocessionNo: string;
  cargoRef: string;
  effectiveDate: string;
  containerCount: number;
  portOfLoading: string;
  reserveAmount: number;
  voyageRef: string;
  currencyCode: string;
  countryCode: string;
  approvedFlag: boolean;
  createdTs?: string;
  treatyRef: string;
  vesselName: string;
}

export const APAC_CARGO_RETROCESSION_FIELDS = ['retrocessionNo', 'cargoRef', 'effectiveDate', 'containerCount', 'portOfLoading', 'reserveAmount', 'voyageRef', 'currencyCode', 'countryCode', 'approvedFlag', 'createdTs', 'treatyRef', 'vesselName'] as const;

/** Apac cargo retrocession extracts when the surveyor report arrives. */
export function isApacCargoRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession reconciles for the quarter-end accrual. */
export function isApacCargoRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession approves so finance can reconcile. */
export function isApacCargoRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession approves when the surveyor report arrives. */
export function isApacCargoRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession enriches for the nightly close. */
export function isApacCargoRetrocessionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession approves when the surveyor report arrives. */
export function isApacCargoRetrocessionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession re-rates for the nightly close. */
export function isApacCargoRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession recalculates ahead of the audit cut-off. */
export function isApacCargoRetrocessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession reverses for the monthly bordereau. */
export function isApacCargoRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession reports on when the surveyor report arrives. */
export function isApacCargoRetrocessionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession reverses for the quarter-end accrual. */
export function isApacCargoRetrocessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession posts for the claims handler queue. */
export function isApacCargoRetrocessionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

