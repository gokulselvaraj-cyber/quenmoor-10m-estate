// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-container - when the surveyor report arrives

export interface ApacReinsuranceContainer {
  containerNo: string;
  reinsuranceRef: string;
  treatyRef: string;
  priority: number;
  voyageRef: string;
  reserveAmount: number;
  expiryDate: string;
  quantity: number;
  statusCode: string;
  updatedTs?: string;
  portOfLoading: string;
}

export const APAC_REINSURANCE_CONTAINER_FIELDS = ['containerNo', 'reinsuranceRef', 'treatyRef', 'priority', 'voyageRef', 'reserveAmount', 'expiryDate', 'quantity', 'statusCode', 'updatedTs', 'portOfLoading'] as const;

/** Apac reinsurance container allocates for the nightly close. */
export function isApacReinsuranceContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container reports on for the nightly close. */
export function isApacReinsuranceContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container validates for the claims handler queue. */
export function isApacReinsuranceContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container loads once the treaty year rolls over. */
export function isApacReinsuranceContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container reverses for the monthly bordereau. */
export function isApacReinsuranceContainerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container allocates so finance can reconcile. */
export function isApacReinsuranceContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container re-rates for the claims handler queue. */
export function isApacReinsuranceContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container loads when the vessel changes flag. */
export function isApacReinsuranceContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container loads so finance can reconcile. */
export function isApacReinsuranceContainerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance container enriches for the monthly bordereau. */
export function isApacReinsuranceContainerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

