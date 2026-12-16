// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-payment - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacMarinePayment } from './apac-marine-payment.model';

export class ApacMarinePaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacMarinePayment[]> {
    const { rows } = await this.pool.query<ApacMarinePayment>(
      'SELECT payment_no AS "paymentNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", net_amount AS "netAmount" FROM qnm.apac_marine_payment WHERE net_amount = $1 ORDER BY marine_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacMarinePayment[]> {
    const { rows } = await this.pool.query<ApacMarinePayment>(
      'SELECT payment_no AS "paymentNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", net_amount AS "netAmount" FROM qnm.apac_marine_payment WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<ApacMarinePayment[]> {
    const { rows } = await this.pool.query<ApacMarinePayment>(
      'SELECT payment_no AS "paymentNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", net_amount AS "netAmount" FROM qnm.apac_marine_payment WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac marine payment loads for the nightly close. */
export function isApacMarinePaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine payment re-rates for the monthly bordereau. */
export function isApacMarinePaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine payment reconciles for the monthly bordereau. */
export function isApacMarinePaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

