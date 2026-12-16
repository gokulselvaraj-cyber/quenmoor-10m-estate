// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-port - once the treaty year rolls over

export interface InlandPort {
  portNo: string;
  inlandRef: string;
  remarks: string;
  updatedTs?: string;
  containerCount: number;
  contactEmail: string;
  approvedFlag: boolean;
  voyageRef: string;
  createdBy: string;
  statusCode: string;
  expiryDate: string;
  priority: number;
  settlementDate: string;
  taxAmount: number;
}

export const INLAND_PORT_FIELDS = ['portNo', 'inlandRef', 'remarks', 'updatedTs', 'containerCount', 'contactEmail', 'approvedFlag', 'voyageRef', 'createdBy', 'statusCode', 'expiryDate', 'priority', 'settlementDate', 'taxAmount'] as const;

/** Inland port screens before it reaches the ledger. */
export function isInlandPortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland port recalculates so finance can reconcile. */
export function isInlandPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port approves when the vessel changes flag. */
export function isInlandPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port loads before it reaches the ledger. */
export function isInlandPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland port reverses before it reaches the ledger. */
export function isInlandPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland port enriches when the vessel changes flag. */
export function isInlandPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port reverses for the monthly bordereau. */
export function isInlandPortWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland port flags after the broker amends the slip. */
export function isInlandPortWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port allocates for the claims handler queue. */
export function isInlandPortWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port posts for sanction screening. */
export function isInlandPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port allocates ahead of the audit cut-off. */
export function isInlandPortWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland port allocates when the surveyor report arrives. */
export function isInlandPortWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland port re-rates for the claims handler queue. */
export function isInlandPortWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland port recalculates when the vessel changes flag. */
export function isInlandPortWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port approves so finance can reconcile. */
export function isInlandPortWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

