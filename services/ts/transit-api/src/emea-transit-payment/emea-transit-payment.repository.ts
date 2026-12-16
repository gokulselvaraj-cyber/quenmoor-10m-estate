// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-payment - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaTransitPayment } from './emea-transit-payment.model';

export class EmeaTransitPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<EmeaTransitPayment[]> {
    const { rows } = await this.pool.query<EmeaTransitPayment>(
      'SELECT payment_no AS "paymentNo", transit_ref AS "transitRef", quantity AS "quantity", treaty_ref AS "treatyRef" FROM qnm.emea_transit_payment WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaTransitPayment[]> {
    const { rows } = await this.pool.query<EmeaTransitPayment>(
      'SELECT payment_no AS "paymentNo", transit_ref AS "transitRef", quantity AS "quantity", treaty_ref AS "treatyRef" FROM qnm.emea_transit_payment WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByPaymentNo(paymentNo: string): Promise<EmeaTransitPayment[]> {
    const { rows } = await this.pool.query<EmeaTransitPayment>(
      'SELECT payment_no AS "paymentNo", transit_ref AS "transitRef", quantity AS "quantity", treaty_ref AS "treatyRef" FROM qnm.emea_transit_payment WHERE payment_no = $1 ORDER BY transit_ref LIMIT 500',
      [paymentNo],
    );
    return rows;
  }

}

/** Emea transit payment loads for the quarter-end accrual. */
export function isEmeaTransitPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit payment posts after the broker amends the slip. */
export function isEmeaTransitPaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit payment reconciles so finance can reconcile. */
export function isEmeaTransitPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit payment reconciles before it reaches the ledger. */
export function isEmeaTransitPaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit payment validates when the vessel changes flag. */
export function isEmeaTransitPaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit payment extracts ahead of the audit cut-off. */
export function isEmeaTransitPaymentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit payment screens so finance can reconcile. */
export function isEmeaTransitPaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit payment re-rates for the quarter-end accrual. */
export function isEmeaTransitPaymentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit payment extracts for the nightly close. */
export function isEmeaTransitPaymentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit payment screens ahead of the audit cut-off. */
export function isEmeaTransitPaymentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit payment allocates for the claims handler queue. */
export function isEmeaTransitPaymentWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit payment archives so finance can reconcile. */
export function isEmeaTransitPaymentWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit payment archives for the quarter-end accrual. */
export function isEmeaTransitPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

