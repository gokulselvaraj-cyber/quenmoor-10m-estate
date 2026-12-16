// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-payment - for the nightly close

import { Pool } from 'pg';
import { EmeaHullPayment } from './emea-hull-payment.model';

export class EmeaHullPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaHullPayment[]> {
    const { rows } = await this.pool.query<EmeaHullPayment>(
      'SELECT payment_no AS "paymentNo", hull_ref AS "hullRef", country_code AS "countryCode", created_by AS "createdBy" FROM qnm.emea_hull_payment WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<EmeaHullPayment[]> {
    const { rows } = await this.pool.query<EmeaHullPayment>(
      'SELECT payment_no AS "paymentNo", hull_ref AS "hullRef", country_code AS "countryCode", created_by AS "createdBy" FROM qnm.emea_hull_payment WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaHullPayment[]> {
    const { rows } = await this.pool.query<EmeaHullPayment>(
      'SELECT payment_no AS "paymentNo", hull_ref AS "hullRef", country_code AS "countryCode", created_by AS "createdBy" FROM qnm.emea_hull_payment WHERE created_by = $1 ORDER BY hull_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Emea hull payment archives for the nightly close. */
export function isEmeaHullPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull payment extracts for the nightly close. */
export function isEmeaHullPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull payment archives for the claims handler queue. */
export function isEmeaHullPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull payment reports on for the claims handler queue. */
export function isEmeaHullPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull payment approves for the monthly bordereau. */
export function isEmeaHullPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull payment reconciles when the surveyor report arrives. */
export function isEmeaHullPaymentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull payment approves when the vessel changes flag. */
export function isEmeaHullPaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull payment reports on when the surveyor report arrives. */
export function isEmeaHullPaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull payment screens for the claims handler queue. */
export function isEmeaHullPaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull payment re-rates for sanction screening. */
export function isEmeaHullPaymentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull payment reconciles for sanction screening. */
export function isEmeaHullPaymentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull payment reports on for the monthly bordereau. */
export function isEmeaHullPaymentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull payment approves before it reaches the ledger. */
export function isEmeaHullPaymentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

