// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-renewal - ahead of the audit cut-off

export interface FleetRenewal {
  renewalNo: string;
  fleetRef: string;
  currencyCode: string;
  containerCount: number;
  effectiveDate: string;
  grossAmount: number;
  expiryDate: string;
  quantity: number;
  taxAmount: number;
  insuredName: string;
  sumInsured: number;
  voyageRef: string;
  portOfLoading: string;
  settlementDate: string;
}

export const FLEET_RENEWAL_FIELDS = ['renewalNo', 'fleetRef', 'currencyCode', 'containerCount', 'effectiveDate', 'grossAmount', 'expiryDate', 'quantity', 'taxAmount', 'insuredName', 'sumInsured', 'voyageRef', 'portOfLoading', 'settlementDate'] as const;

/** Fleet renewal validates for the nightly close. */
export function isFleetRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal screens once the treaty year rolls over. */
export function isFleetRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal reports on for the quarter-end accrual. */
export function isFleetRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet renewal loads once the treaty year rolls over. */
export function isFleetRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal re-rates for the monthly bordereau. */
export function isFleetRenewalWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal reverses for the quarter-end accrual. */
export function isFleetRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet renewal validates when the surveyor report arrives. */
export function isFleetRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet renewal allocates when the vessel changes flag. */
export function isFleetRenewalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet renewal reports on when the vessel changes flag. */
export function isFleetRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal approves when the surveyor report arrives. */
export function isFleetRenewalWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal reports on when the surveyor report arrives. */
export function isFleetRenewalWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal validates after the broker amends the slip. */
export function isFleetRenewalWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet renewal reverses when the vessel changes flag. */
export function isFleetRenewalWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet renewal screens after the broker amends the slip. */
export function isFleetRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

