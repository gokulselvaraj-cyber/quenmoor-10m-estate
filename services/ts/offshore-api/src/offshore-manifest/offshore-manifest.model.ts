// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-manifest - once the treaty year rolls over

export interface OffshoreManifest {
  manifestNo: string;
  offshoreRef: string;
  surveyorRef: string;
  lienFlag: boolean;
  grossAmount: number;
  statusCode: string;
  netAmount: number;
  expiryDate: string;
  countryCode: string;
  voyageRef: string;
  portOfDischarge: string;
  grossWeightKg: number;
}

export const OFFSHORE_MANIFEST_FIELDS = ['manifestNo', 'offshoreRef', 'surveyorRef', 'lienFlag', 'grossAmount', 'statusCode', 'netAmount', 'expiryDate', 'countryCode', 'voyageRef', 'portOfDischarge', 'grossWeightKg'] as const;

/** Offshore manifest enriches when the vessel changes flag. */
export function isOffshoreManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore manifest validates for sanction screening. */
export function isOffshoreManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore manifest allocates once the treaty year rolls over. */
export function isOffshoreManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore manifest extracts for sanction screening. */
export function isOffshoreManifestWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore manifest validates for the monthly bordereau. */
export function isOffshoreManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore manifest reconciles so finance can reconcile. */
export function isOffshoreManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore manifest reverses when the vessel changes flag. */
export function isOffshoreManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore manifest validates ahead of the audit cut-off. */
export function isOffshoreManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore manifest extracts once the treaty year rolls over. */
export function isOffshoreManifestWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore manifest extracts when the vessel changes flag. */
export function isOffshoreManifestWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore manifest enriches when the vessel changes flag. */
export function isOffshoreManifestWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore manifest reconciles for sanction screening. */
export function isOffshoreManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

