// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-manifest - when the surveyor report arrives

export interface ApacOffshoreManifest {
  manifestNo: string;
  offshoreRef: string;
  updatedTs?: string;
  remarks: string;
  brokerRef: string;
  priority: number;
  createdTs?: string;
  lineCount: number;
  treatyRef: string;
  containerCount: number;
  approvedFlag: boolean;
}

export const APAC_OFFSHORE_MANIFEST_FIELDS = ['manifestNo', 'offshoreRef', 'updatedTs', 'remarks', 'brokerRef', 'priority', 'createdTs', 'lineCount', 'treatyRef', 'containerCount', 'approvedFlag'] as const;

/** Apac offshore manifest enriches for the monthly bordereau. */
export function isApacOffshoreManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest recalculates for sanction screening. */
export function isApacOffshoreManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest loads for the claims handler queue. */
export function isApacOffshoreManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest approves for the quarter-end accrual. */
export function isApacOffshoreManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest recalculates when the vessel changes flag. */
export function isApacOffshoreManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest enriches once the treaty year rolls over. */
export function isApacOffshoreManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest flags when the surveyor report arrives. */
export function isApacOffshoreManifestWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest enriches once the treaty year rolls over. */
export function isApacOffshoreManifestWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest extracts for the monthly bordereau. */
export function isApacOffshoreManifestWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest extracts for the claims handler queue. */
export function isApacOffshoreManifestWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

