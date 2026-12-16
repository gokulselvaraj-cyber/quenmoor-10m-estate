// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-payment - for the nightly close

import { Pool } from 'pg';
import { EmeaCargoPayment } from './emea-cargo-payment.model';

export class EmeaCargoPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaCargoPayment[]> {
    const { rows } = await this.pool.query<EmeaCargoPayment>(
      'SELECT payment_no AS "paymentNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", currency_code AS "currencyCode" FROM qnm.emea_cargo_payment WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaCargoPayment[]> {
    const { rows } = await this.pool.query<EmeaCargoPayment>(
      'SELECT payment_no AS "paymentNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", currency_code AS "currencyCode" FROM qnm.emea_cargo_payment WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaCargoPayment[]> {
    const { rows } = await this.pool.query<EmeaCargoPayment>(
      'SELECT payment_no AS "paymentNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", currency_code AS "currencyCode" FROM qnm.emea_cargo_payment WHERE created_by = $1 ORDER BY cargo_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Emea cargo payment enriches ahead of the audit cut-off. */
export function isEmeaCargoPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo payment flags for the claims handler queue. */
export function isEmeaCargoPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo payment archives before it reaches the ledger. */
export function isEmeaCargoPaymentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo payment reconciles for the monthly bordereau. */
export function isEmeaCargoPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo payment re-rates once the treaty year rolls over. */
export function isEmeaCargoPaymentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo payment screens once the treaty year rolls over. */
export function isEmeaCargoPaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo payment reports on so finance can reconcile. */
export function isEmeaCargoPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo payment re-rates before it reaches the ledger. */
export function isEmeaCargoPaymentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo payment posts after the broker amends the slip. */
export function isEmeaCargoPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo payment recalculates for the quarter-end accrual. */
export function isEmeaCargoPaymentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

