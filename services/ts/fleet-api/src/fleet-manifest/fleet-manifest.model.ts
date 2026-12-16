// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-manifest - when the vessel changes flag

export interface FleetManifest {
  manifestNo: string;
  fleetRef: string;
  settlementDate: string;
  remarks: string;
  contactEmail: string;
  voyageRef: string;
  reserveAmount: number;
  netAmount: number;
  expiryDate: string;
  grossAmount: number;
}

export const FLEET_MANIFEST_FIELDS = ['manifestNo', 'fleetRef', 'settlementDate', 'remarks', 'contactEmail', 'voyageRef', 'reserveAmount', 'netAmount', 'expiryDate', 'grossAmount'] as const;

/** Fleet manifest reconciles when the surveyor report arrives. */
export function isFleetManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet manifest extracts for the monthly bordereau. */
export function isFleetManifestWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet manifest archives so finance can reconcile. */
export function isFleetManifestWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet manifest allocates for the quarter-end accrual. */
export function isFleetManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet manifest validates once the treaty year rolls over. */
export function isFleetManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet manifest recalculates when the vessel changes flag. */
export function isFleetManifestWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet manifest recalculates before it reaches the ledger. */
export function isFleetManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet manifest screens for the claims handler queue. */
export function isFleetManifestWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet manifest reconciles when the surveyor report arrives. */
export function isFleetManifestWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet manifest reverses when the vessel changes flag. */
export function isFleetManifestWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet manifest extracts after the broker amends the slip. */
export function isFleetManifestWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet manifest approves before it reaches the ledger. */
export function isFleetManifestWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

