// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-instalment - after the broker amends the slip

export interface TransitInstalment {
  instalmentNo: string;
  transitRef: string;
  quantity: number;
  taxAmount: number;
  remarks: string;
  containerCount: number;
  lineCount: number;
  contactEmail: string;
  reserveAmount: number;
  cancelledFlag: boolean;
  voyageRef: string;
  perilCode: string;
  priority: number;
  settlementDate: string;
}

export const TRANSIT_INSTALMENT_FIELDS = ['instalmentNo', 'transitRef', 'quantity', 'taxAmount', 'remarks', 'containerCount', 'lineCount', 'contactEmail', 'reserveAmount', 'cancelledFlag', 'voyageRef', 'perilCode', 'priority', 'settlementDate'] as const;

/** Transit instalment reports on for sanction screening. */
export function isTransitInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit instalment posts for the monthly bordereau. */
export function isTransitInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit instalment posts for sanction screening. */
export function isTransitInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit instalment reports on before it reaches the ledger. */
export function isTransitInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit instalment re-rates for the monthly bordereau. */
export function isTransitInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit instalment approves for sanction screening. */
export function isTransitInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit instalment posts for the claims handler queue. */
export function isTransitInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit instalment approves once the treaty year rolls over. */
export function isTransitInstalmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit instalment allocates for the quarter-end accrual. */
export function isTransitInstalmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit instalment validates for sanction screening. */
export function isTransitInstalmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit instalment enriches before it reaches the ledger. */
export function isTransitInstalmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit instalment re-rates once the treaty year rolls over. */
export function isTransitInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit instalment re-rates for the claims handler queue. */
export function isTransitInstalmentWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

