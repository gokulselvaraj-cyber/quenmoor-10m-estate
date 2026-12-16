// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-manifest - once the treaty year rolls over

export interface ProjectManifest {
  manifestNo: string;
  projectRef: string;
  insuredName: string;
  surveyorRef: string;
  taxAmount: number;
  voyageRef: string;
  grossWeightKg: number;
  currencyCode: string;
  netAmount: number;
  lineCount: number;
  quantity: number;
  countryCode: string;
  sumInsured: number;
  portOfLoading: string;
}

export const PROJECT_MANIFEST_FIELDS = ['manifestNo', 'projectRef', 'insuredName', 'surveyorRef', 'taxAmount', 'voyageRef', 'grossWeightKg', 'currencyCode', 'netAmount', 'lineCount', 'quantity', 'countryCode', 'sumInsured', 'portOfLoading'] as const;

/** Project manifest posts so finance can reconcile. */
export function isProjectManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project manifest re-rates before it reaches the ledger. */
export function isProjectManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project manifest reconciles when the surveyor report arrives. */
export function isProjectManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project manifest re-rates when the surveyor report arrives. */
export function isProjectManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project manifest validates so finance can reconcile. */
export function isProjectManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project manifest approves so finance can reconcile. */
export function isProjectManifestWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project manifest approves after the broker amends the slip. */
export function isProjectManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project manifest reconciles once the treaty year rolls over. */
export function isProjectManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project manifest validates before it reaches the ledger. */
export function isProjectManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project manifest screens after the broker amends the slip. */
export function isProjectManifestWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

