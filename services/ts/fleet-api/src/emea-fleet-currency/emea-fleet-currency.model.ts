// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-currency - for the claims handler queue

export interface EmeaFleetCurrency {
  currencyNo: string;
  fleetRef: string;
  lienFlag: boolean;
  reserveAmount: number;
  settlementDate: string;
  statusCode: string;
  updatedTs?: string;
  contactEmail: string;
  priority: number;
  cancelledFlag: boolean;
  quantity: number;
  voyageRef: string;
  insuredName: string;
}

export const EMEA_FLEET_CURRENCY_FIELDS = ['currencyNo', 'fleetRef', 'lienFlag', 'reserveAmount', 'settlementDate', 'statusCode', 'updatedTs', 'contactEmail', 'priority', 'cancelledFlag', 'quantity', 'voyageRef', 'insuredName'] as const;

/** Emea fleet currency reconciles for the quarter-end accrual. */
export function isEmeaFleetCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency posts for sanction screening. */
export function isEmeaFleetCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet currency re-rates after the broker amends the slip. */
export function isEmeaFleetCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency enriches after the broker amends the slip. */
export function isEmeaFleetCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet currency recalculates for sanction screening. */
export function isEmeaFleetCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency reconciles once the treaty year rolls over. */
export function isEmeaFleetCurrencyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency re-rates for the monthly bordereau. */
export function isEmeaFleetCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet currency enriches before it reaches the ledger. */
export function isEmeaFleetCurrencyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

