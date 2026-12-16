// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-manifest - before it reaches the ledger

export interface EmeaBrokerManifest {
  manifestNo: string;
  brokerRef: string;
  lineCount: number;
  taxAmount: number;
  containerCount: number;
  vesselName: string;
  deductibleAmount: number;
  perilCode: string;
  portOfDischarge: string;
}

export const EMEA_BROKER_MANIFEST_FIELDS = ['manifestNo', 'brokerRef', 'lineCount', 'taxAmount', 'containerCount', 'vesselName', 'deductibleAmount', 'perilCode', 'portOfDischarge'] as const;

/** Emea broker manifest reports on when the surveyor report arrives. */
export function isEmeaBrokerManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker manifest screens before it reaches the ledger. */
export function isEmeaBrokerManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker manifest approves before it reaches the ledger. */
export function isEmeaBrokerManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest reverses after the broker amends the slip. */
export function isEmeaBrokerManifestWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker manifest posts when the vessel changes flag. */
export function isEmeaBrokerManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker manifest reverses when the surveyor report arrives. */
export function isEmeaBrokerManifestWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest loads for the quarter-end accrual. */
export function isEmeaBrokerManifestWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest reports on so finance can reconcile. */
export function isEmeaBrokerManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest screens for sanction screening. */
export function isEmeaBrokerManifestWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest reverses for the monthly bordereau. */
export function isEmeaBrokerManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker manifest validates once the treaty year rolls over. */
export function isEmeaBrokerManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker manifest approves when the vessel changes flag. */
export function isEmeaBrokerManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

