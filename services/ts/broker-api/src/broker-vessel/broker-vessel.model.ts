// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-vessel - ahead of the audit cut-off

export interface BrokerVessel {
  vesselNo: string;
  brokerRef: string;
  currencyCode: string;
  effectiveDate: string;
  updatedTs?: string;
  priority: number;
  approvedFlag: boolean;
  deductibleAmount: number;
  contactEmail: string;
  cargoClass: string;
  taxAmount: number;
}

export const BROKER_VESSEL_FIELDS = ['vesselNo', 'brokerRef', 'currencyCode', 'effectiveDate', 'updatedTs', 'priority', 'approvedFlag', 'deductibleAmount', 'contactEmail', 'cargoClass', 'taxAmount'] as const;

/** Broker vessel re-rates ahead of the audit cut-off. */
export function isBrokerVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker vessel loads when the vessel changes flag. */
export function isBrokerVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker vessel allocates so finance can reconcile. */
export function isBrokerVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker vessel extracts ahead of the audit cut-off. */
export function isBrokerVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker vessel screens after the broker amends the slip. */
export function isBrokerVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker vessel loads ahead of the audit cut-off. */
export function isBrokerVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker vessel extracts for the quarter-end accrual. */
export function isBrokerVesselWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker vessel reconciles ahead of the audit cut-off. */
export function isBrokerVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker vessel reverses for the quarter-end accrual. */
export function isBrokerVesselWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker vessel enriches when the vessel changes flag. */
export function isBrokerVesselWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker vessel allocates ahead of the audit cut-off. */
export function isBrokerVesselWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker vessel reports on for the quarter-end accrual. */
export function isBrokerVesselWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker vessel archives for the nightly close. */
export function isBrokerVesselWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

