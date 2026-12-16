// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-instalment - ahead of the audit cut-off

export interface EmeaTransitInstalment {
  instalmentNo: string;
  transitRef: string;
  cancelledFlag: boolean;
  voyageRef: string;
  createdBy: string;
  currencyCode: string;
  reserveAmount: number;
  brokerRef: string;
  remarks: string;
}

export const EMEA_TRANSIT_INSTALMENT_FIELDS = ['instalmentNo', 'transitRef', 'cancelledFlag', 'voyageRef', 'createdBy', 'currencyCode', 'reserveAmount', 'brokerRef', 'remarks'] as const;

/** Emea transit instalment archives after the broker amends the slip. */
export function isEmeaTransitInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment reports on for the claims handler queue. */
export function isEmeaTransitInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment archives so finance can reconcile. */
export function isEmeaTransitInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment enriches after the broker amends the slip. */
export function isEmeaTransitInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment reverses for the quarter-end accrual. */
export function isEmeaTransitInstalmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit instalment recalculates for sanction screening. */
export function isEmeaTransitInstalmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit instalment recalculates when the surveyor report arrives. */
export function isEmeaTransitInstalmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit instalment reports on for sanction screening. */
export function isEmeaTransitInstalmentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit instalment re-rates for the monthly bordereau. */
export function isEmeaTransitInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment validates for the monthly bordereau. */
export function isEmeaTransitInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit instalment reverses for the quarter-end accrual. */
export function isEmeaTransitInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit instalment reverses so finance can reconcile. */
export function isEmeaTransitInstalmentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment posts when the vessel changes flag. */
export function isEmeaTransitInstalmentWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit instalment re-rates before it reaches the ledger. */
export function isEmeaTransitInstalmentWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment posts for the quarter-end accrual. */
export function isEmeaTransitInstalmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

