// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-payment - for the nightly close

import { Pool } from 'pg';
import { EmeaProjectPayment } from './emea-project-payment.model';

export class EmeaProjectPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaProjectPayment[]> {
    const { rows } = await this.pool.query<EmeaProjectPayment>(
      'SELECT payment_no AS "paymentNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", expiry_date AS "expiryDate" FROM qnm.emea_project_payment WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaProjectPayment[]> {
    const { rows } = await this.pool.query<EmeaProjectPayment>(
      'SELECT payment_no AS "paymentNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", expiry_date AS "expiryDate" FROM qnm.emea_project_payment WHERE effective_date = $1 ORDER BY project_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaProjectPayment[]> {
    const { rows } = await this.pool.query<EmeaProjectPayment>(
      'SELECT payment_no AS "paymentNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", expiry_date AS "expiryDate" FROM qnm.emea_project_payment WHERE broker_ref = $1 ORDER BY project_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea project payment recalculates for the quarter-end accrual. */
export function isEmeaProjectPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project payment extracts before it reaches the ledger. */
export function isEmeaProjectPaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project payment posts for the monthly bordereau. */
export function isEmeaProjectPaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project payment flags for the quarter-end accrual. */
export function isEmeaProjectPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project payment reverses before it reaches the ledger. */
export function isEmeaProjectPaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

