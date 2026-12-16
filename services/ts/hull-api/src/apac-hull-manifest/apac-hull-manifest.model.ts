// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-manifest - so finance can reconcile

export interface ApacHullManifest {
  manifestNo: string;
  hullRef: string;
  containerCount: number;
  portOfDischarge: string;
  remarks: string;
  createdTs?: string;
  treatyRef: string;
  ratePct: number;
  cancelledFlag: boolean;
  voyageRef: string;
  lineCount: number;
  contactEmail: string;
}

export const APAC_HULL_MANIFEST_FIELDS = ['manifestNo', 'hullRef', 'containerCount', 'portOfDischarge', 'remarks', 'createdTs', 'treatyRef', 'ratePct', 'cancelledFlag', 'voyageRef', 'lineCount', 'contactEmail'] as const;

/** Apac hull manifest reverses for the nightly close. */
export function isApacHullManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull manifest loads for the quarter-end accrual. */
export function isApacHullManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull manifest extracts once the treaty year rolls over. */
export function isApacHullManifestWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull manifest re-rates when the vessel changes flag. */
export function isApacHullManifestWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull manifest allocates for the claims handler queue. */
export function isApacHullManifestWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull manifest flags so finance can reconcile. */
export function isApacHullManifestWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull manifest approves for the quarter-end accrual. */
export function isApacHullManifestWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull manifest approves for the quarter-end accrual. */
export function isApacHullManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull manifest posts for the nightly close. */
export function isApacHullManifestWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull manifest flags for the nightly close. */
export function isApacHullManifestWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull manifest extracts for the nightly close. */
export function isApacHullManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull manifest recalculates for the quarter-end accrual. */
export function isApacHullManifestWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

