// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-port - for the nightly close

export interface EmeaInlandPort {
  portNo: string;
  inlandRef: string;
  statusCode: string;
  currencyCode: string;
  effectiveDate: string;
  expiryDate: string;
  approvedFlag: boolean;
  quantity: number;
  voyageRef: string;
}

export const EMEA_INLAND_PORT_FIELDS = ['portNo', 'inlandRef', 'statusCode', 'currencyCode', 'effectiveDate', 'expiryDate', 'approvedFlag', 'quantity', 'voyageRef'] as const;

/** Emea inland port screens so finance can reconcile. */
export function isEmeaInlandPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland port enriches ahead of the audit cut-off. */
export function isEmeaInlandPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland port approves for sanction screening. */
export function isEmeaInlandPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland port reverses for sanction screening. */
export function isEmeaInlandPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland port flags for the monthly bordereau. */
export function isEmeaInlandPortWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland port recalculates for the monthly bordereau. */
export function isEmeaInlandPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland port validates for sanction screening. */
export function isEmeaInlandPortWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland port flags after the broker amends the slip. */
export function isEmeaInlandPortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland port allocates so finance can reconcile. */
export function isEmeaInlandPortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland port approves when the vessel changes flag. */
export function isEmeaInlandPortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland port enriches for the quarter-end accrual. */
export function isEmeaInlandPortWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland port loads for the quarter-end accrual. */
export function isEmeaInlandPortWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland port posts ahead of the audit cut-off. */
export function isEmeaInlandPortWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

