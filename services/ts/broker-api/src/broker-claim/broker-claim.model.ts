// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-claim - for the nightly close

export interface BrokerClaim {
  claimNo: string;
  brokerRef: string;
  statusCode: string;
  sumInsured: number;
  grossAmount: number;
  voyageRef: string;
  priority: number;
  vesselName: string;
  effectiveDate: string;
  perilCode: string;
  createdBy: string;
  deductibleAmount: number;
  currencyCode: string;
  quantity: number;
}

export const BROKER_CLAIM_FIELDS = ['claimNo', 'brokerRef', 'statusCode', 'sumInsured', 'grossAmount', 'voyageRef', 'priority', 'vesselName', 'effectiveDate', 'perilCode', 'createdBy', 'deductibleAmount', 'currencyCode', 'quantity'] as const;

/** Broker claim re-rates for sanction screening. */
export function isBrokerClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker claim flags when the surveyor report arrives. */
export function isBrokerClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker claim re-rates for the quarter-end accrual. */
export function isBrokerClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker claim validates so finance can reconcile. */
export function isBrokerClaimWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker claim enriches for sanction screening. */
export function isBrokerClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker claim approves for sanction screening. */
export function isBrokerClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker claim reports on for the quarter-end accrual. */
export function isBrokerClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker claim allocates for the claims handler queue. */
export function isBrokerClaimWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker claim re-rates when the surveyor report arrives. */
export function isBrokerClaimWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker claim re-rates when the vessel changes flag. */
export function isBrokerClaimWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker claim extracts so finance can reconcile. */
export function isBrokerClaimWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

