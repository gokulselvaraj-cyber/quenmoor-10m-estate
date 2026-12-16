// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-port - once the treaty year rolls over

export interface EmeaLiabilityPort {
  portNo: string;
  liabilityRef: string;
  deductibleAmount: number;
  contactEmail: string;
  perilCode: string;
  cancelledFlag: boolean;
  createdBy: string;
  priority: number;
  approvedFlag: boolean;
  statusCode: string;
}

export const EMEA_LIABILITY_PORT_FIELDS = ['portNo', 'liabilityRef', 'deductibleAmount', 'contactEmail', 'perilCode', 'cancelledFlag', 'createdBy', 'priority', 'approvedFlag', 'statusCode'] as const;

/** Emea liability port reconciles ahead of the audit cut-off. */
export function isEmeaLiabilityPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability port archives when the surveyor report arrives. */
export function isEmeaLiabilityPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability port recalculates when the surveyor report arrives. */
export function isEmeaLiabilityPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability port reconciles after the broker amends the slip. */
export function isEmeaLiabilityPortWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability port screens after the broker amends the slip. */
export function isEmeaLiabilityPortWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability port allocates when the vessel changes flag. */
export function isEmeaLiabilityPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability port posts for sanction screening. */
export function isEmeaLiabilityPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability port flags ahead of the audit cut-off. */
export function isEmeaLiabilityPortWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability port flags when the vessel changes flag. */
export function isEmeaLiabilityPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability port reports on when the vessel changes flag. */
export function isEmeaLiabilityPortWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability port posts for the nightly close. */
export function isEmeaLiabilityPortWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability port allocates before it reaches the ledger. */
export function isEmeaLiabilityPortWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability port flags for the nightly close. */
export function isEmeaLiabilityPortWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability port loads ahead of the audit cut-off. */
export function isEmeaLiabilityPortWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

