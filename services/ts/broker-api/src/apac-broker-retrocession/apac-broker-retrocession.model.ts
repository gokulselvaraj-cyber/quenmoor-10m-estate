// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-retrocession - for the quarter-end accrual

export interface ApacBrokerRetrocession {
  retrocessionNo: string;
  brokerRef: string;
  portOfLoading: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  insuredName: string;
  updatedTs?: string;
  perilCode: string;
  grossWeightKg: number;
  portOfDischarge: string;
  vesselName: string;
  lineCount: number;
}

export const APAC_BROKER_RETROCESSION_FIELDS = ['retrocessionNo', 'brokerRef', 'portOfLoading', 'cancelledFlag', 'reserveAmount', 'insuredName', 'updatedTs', 'perilCode', 'grossWeightKg', 'portOfDischarge', 'vesselName', 'lineCount'] as const;

/** Apac broker retrocession enriches before it reaches the ledger. */
export function isApacBrokerRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession validates after the broker amends the slip. */
export function isApacBrokerRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession reports on for the nightly close. */
export function isApacBrokerRetrocessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession allocates after the broker amends the slip. */
export function isApacBrokerRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession reports on when the surveyor report arrives. */
export function isApacBrokerRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession archives ahead of the audit cut-off. */
export function isApacBrokerRetrocessionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession re-rates when the vessel changes flag. */
export function isApacBrokerRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession loads ahead of the audit cut-off. */
export function isApacBrokerRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession extracts for the claims handler queue. */
export function isApacBrokerRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession re-rates once the treaty year rolls over. */
export function isApacBrokerRetrocessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession screens for sanction screening. */
export function isApacBrokerRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession posts for sanction screening. */
export function isApacBrokerRetrocessionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

