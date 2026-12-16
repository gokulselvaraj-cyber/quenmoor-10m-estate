// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-payment - for the claims handler queue

export interface EmeaFleetPayment {
  paymentNo: string;
  fleetRef: string;
  lienFlag: boolean;
  lineCount: number;
  cargoClass: string;
  priority: number;
  reserveAmount: number;
  netAmount: number;
  createdTs?: string;
}

export const EMEA_FLEET_PAYMENT_FIELDS = ['paymentNo', 'fleetRef', 'lienFlag', 'lineCount', 'cargoClass', 'priority', 'reserveAmount', 'netAmount', 'createdTs'] as const;

/** Emea fleet payment extracts for the nightly close. */
export function isEmeaFleetPaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet payment allocates for the monthly bordereau. */
export function isEmeaFleetPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet payment approves for the nightly close. */
export function isEmeaFleetPaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet payment flags once the treaty year rolls over. */
export function isEmeaFleetPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet payment reverses for the nightly close. */
export function isEmeaFleetPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet payment loads when the vessel changes flag. */
export function isEmeaFleetPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet payment extracts when the surveyor report arrives. */
export function isEmeaFleetPaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet payment allocates before it reaches the ledger. */
export function isEmeaFleetPaymentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet payment approves after the broker amends the slip. */
export function isEmeaFleetPaymentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet payment re-rates so finance can reconcile. */
export function isEmeaFleetPaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

