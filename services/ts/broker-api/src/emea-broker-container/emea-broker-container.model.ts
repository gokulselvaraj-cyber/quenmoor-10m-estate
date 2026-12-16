// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-container - for the quarter-end accrual

export interface EmeaBrokerContainer {
  containerNo: string;
  brokerRef: string;
  currencyCode: string;
  voyageRef: string;
  grossAmount: number;
  netAmount: number;
  insuredName: string;
  createdBy: string;
  lienFlag: boolean;
  portOfDischarge: string;
  remarks: string;
  contactEmail: string;
  createdTs?: string;
}

export const EMEA_BROKER_CONTAINER_FIELDS = ['containerNo', 'brokerRef', 'currencyCode', 'voyageRef', 'grossAmount', 'netAmount', 'insuredName', 'createdBy', 'lienFlag', 'portOfDischarge', 'remarks', 'contactEmail', 'createdTs'] as const;

/** Emea broker container approves after the broker amends the slip. */
export function isEmeaBrokerContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker container recalculates for sanction screening. */
export function isEmeaBrokerContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker container enriches before it reaches the ledger. */
export function isEmeaBrokerContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker container loads after the broker amends the slip. */
export function isEmeaBrokerContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker container approves so finance can reconcile. */
export function isEmeaBrokerContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker container flags before it reaches the ledger. */
export function isEmeaBrokerContainerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker container approves for the nightly close. */
export function isEmeaBrokerContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker container screens for the nightly close. */
export function isEmeaBrokerContainerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker container re-rates before it reaches the ledger. */
export function isEmeaBrokerContainerWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker container re-rates for sanction screening. */
export function isEmeaBrokerContainerWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker container extracts for the nightly close. */
export function isEmeaBrokerContainerWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker container allocates for sanction screening. */
export function isEmeaBrokerContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

