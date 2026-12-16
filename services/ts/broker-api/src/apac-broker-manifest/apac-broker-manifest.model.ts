// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-manifest - ahead of the audit cut-off

export interface ApacBrokerManifest {
  manifestNo: string;
  brokerRef: string;
  contactEmail: string;
  sumInsured: number;
  containerCount: number;
  ratePct: number;
  voyageRef: string;
  netAmount: number;
  grossWeightKg: number;
  expiryDate: string;
}

export const APAC_BROKER_MANIFEST_FIELDS = ['manifestNo', 'brokerRef', 'contactEmail', 'sumInsured', 'containerCount', 'ratePct', 'voyageRef', 'netAmount', 'grossWeightKg', 'expiryDate'] as const;

/** Apac broker manifest validates after the broker amends the slip. */
export function isApacBrokerManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker manifest screens after the broker amends the slip. */
export function isApacBrokerManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker manifest recalculates for sanction screening. */
export function isApacBrokerManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker manifest enriches when the vessel changes flag. */
export function isApacBrokerManifestWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker manifest validates for the claims handler queue. */
export function isApacBrokerManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker manifest reverses for the claims handler queue. */
export function isApacBrokerManifestWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker manifest recalculates when the surveyor report arrives. */
export function isApacBrokerManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker manifest screens so finance can reconcile. */
export function isApacBrokerManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker manifest recalculates after the broker amends the slip. */
export function isApacBrokerManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker manifest reports on after the broker amends the slip. */
export function isApacBrokerManifestWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker manifest posts so finance can reconcile. */
export function isApacBrokerManifestWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker manifest screens for the nightly close. */
export function isApacBrokerManifestWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker manifest allocates for the quarter-end accrual. */
export function isApacBrokerManifestWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker manifest enriches for sanction screening. */
export function isApacBrokerManifestWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

