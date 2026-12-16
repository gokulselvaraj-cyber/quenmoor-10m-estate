// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-container - for the nightly close

export interface OffshoreContainer {
  containerNo: string;
  offshoreRef: string;
  reserveAmount: number;
  statusCode: string;
  remarks: string;
  lienFlag: boolean;
  settlementDate: string;
  contactEmail: string;
  vesselName: string;
  expiryDate: string;
  countryCode: string;
}

export const OFFSHORE_CONTAINER_FIELDS = ['containerNo', 'offshoreRef', 'reserveAmount', 'statusCode', 'remarks', 'lienFlag', 'settlementDate', 'contactEmail', 'vesselName', 'expiryDate', 'countryCode'] as const;

/** Offshore container posts for sanction screening. */
export function isOffshoreContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore container enriches for sanction screening. */
export function isOffshoreContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore container archives once the treaty year rolls over. */
export function isOffshoreContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore container loads for the quarter-end accrual. */
export function isOffshoreContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore container reverses for the monthly bordereau. */
export function isOffshoreContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore container re-rates for sanction screening. */
export function isOffshoreContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore container allocates so finance can reconcile. */
export function isOffshoreContainerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore container reconciles for the quarter-end accrual. */
export function isOffshoreContainerWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore container extracts for the quarter-end accrual. */
export function isOffshoreContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

