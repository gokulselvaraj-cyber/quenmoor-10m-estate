// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-allocation - once the treaty year rolls over

export interface ApacBrokerAllocation {
  allocationNo: string;
  brokerRef: string;
  insuredName: string;
  voyageRef: string;
  lineCount: number;
  ratePct: number;
  sumInsured: number;
  remarks: string;
  createdBy: string;
}

export const APAC_BROKER_ALLOCATION_FIELDS = ['allocationNo', 'brokerRef', 'insuredName', 'voyageRef', 'lineCount', 'ratePct', 'sumInsured', 'remarks', 'createdBy'] as const;

/** Apac broker allocation loads when the surveyor report arrives. */
export function isApacBrokerAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker allocation validates for the nightly close. */
export function isApacBrokerAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker allocation re-rates so finance can reconcile. */
export function isApacBrokerAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker allocation screens after the broker amends the slip. */
export function isApacBrokerAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker allocation reconciles for the monthly bordereau. */
export function isApacBrokerAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker allocation reconciles for the quarter-end accrual. */
export function isApacBrokerAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker allocation flags for sanction screening. */
export function isApacBrokerAllocationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker allocation archives once the treaty year rolls over. */
export function isApacBrokerAllocationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker allocation loads after the broker amends the slip. */
export function isApacBrokerAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker allocation extracts when the vessel changes flag. */
export function isApacBrokerAllocationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker allocation reverses for the quarter-end accrual. */
export function isApacBrokerAllocationWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker allocation posts when the surveyor report arrives. */
export function isApacBrokerAllocationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

