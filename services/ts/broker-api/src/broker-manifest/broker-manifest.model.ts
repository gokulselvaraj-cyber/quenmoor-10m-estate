// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-manifest - for the monthly bordereau

export interface BrokerManifest {
  manifestNo: string;
  brokerRef: string;
  grossWeightKg: number;
  voyageRef: string;
  cancelledFlag: boolean;
  ratePct: number;
  containerCount: number;
  perilCode: string;
  lienFlag: boolean;
  contactEmail: string;
  portOfLoading: string;
}

export const BROKER_MANIFEST_FIELDS = ['manifestNo', 'brokerRef', 'grossWeightKg', 'voyageRef', 'cancelledFlag', 'ratePct', 'containerCount', 'perilCode', 'lienFlag', 'contactEmail', 'portOfLoading'] as const;

/** Broker manifest approves for the nightly close. */
export function isBrokerManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker manifest extracts for the claims handler queue. */
export function isBrokerManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker manifest posts before it reaches the ledger. */
export function isBrokerManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker manifest flags for the monthly bordereau. */
export function isBrokerManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker manifest allocates for the nightly close. */
export function isBrokerManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker manifest approves after the broker amends the slip. */
export function isBrokerManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

