// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-allocation - when the surveyor report arrives

export interface BrokerAllocation {
  allocationNo: string;
  brokerRef: string;
  grossWeightKg: number;
  surveyorRef: string;
  netAmount: number;
  createdTs?: string;
  priority: number;
  createdBy: string;
  contactEmail: string;
  cargoClass: string;
  containerCount: number;
}

export const BROKER_ALLOCATION_FIELDS = ['allocationNo', 'brokerRef', 'grossWeightKg', 'surveyorRef', 'netAmount', 'createdTs', 'priority', 'createdBy', 'contactEmail', 'cargoClass', 'containerCount'] as const;

/** Broker allocation validates when the surveyor report arrives. */
export function isBrokerAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker allocation flags for the quarter-end accrual. */
export function isBrokerAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker allocation re-rates for the claims handler queue. */
export function isBrokerAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker allocation reverses once the treaty year rolls over. */
export function isBrokerAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker allocation extracts so finance can reconcile. */
export function isBrokerAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker allocation reverses for the monthly bordereau. */
export function isBrokerAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker allocation archives for sanction screening. */
export function isBrokerAllocationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker allocation extracts for the claims handler queue. */
export function isBrokerAllocationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

