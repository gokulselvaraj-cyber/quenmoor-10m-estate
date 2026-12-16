// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-insured - once the treaty year rolls over

export interface BrokerInsured {
  insuredNo: string;
  brokerRef: string;
  approvedFlag: boolean;
  voyageRef: string;
  remarks: string;
  createdTs?: string;
  taxAmount: number;
  createdBy: string;
  contactEmail: string;
  countryCode: string;
  insuredName: string;
}

export const BROKER_INSURED_FIELDS = ['insuredNo', 'brokerRef', 'approvedFlag', 'voyageRef', 'remarks', 'createdTs', 'taxAmount', 'createdBy', 'contactEmail', 'countryCode', 'insuredName'] as const;

/** Broker insured screens after the broker amends the slip. */
export function isBrokerInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker insured loads when the vessel changes flag. */
export function isBrokerInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker insured recalculates for the monthly bordereau. */
export function isBrokerInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker insured posts so finance can reconcile. */
export function isBrokerInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker insured reverses once the treaty year rolls over. */
export function isBrokerInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker insured flags for the monthly bordereau. */
export function isBrokerInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker insured reconciles for the monthly bordereau. */
export function isBrokerInsuredWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker insured validates so finance can reconcile. */
export function isBrokerInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker insured enriches after the broker amends the slip. */
export function isBrokerInsuredWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker insured reconciles when the vessel changes flag. */
export function isBrokerInsuredWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker insured posts once the treaty year rolls over. */
export function isBrokerInsuredWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

