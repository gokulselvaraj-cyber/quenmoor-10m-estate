// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-payment - for sanction screening

import { Pool } from 'pg';
import { EmeaReinsurancePayment } from './emea-reinsurance-payment.model';

export class EmeaReinsurancePaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaReinsurancePayment[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePayment>(
      'SELECT payment_no AS "paymentNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_payment WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByLienFlag2(lienFlag: boolean): Promise<EmeaReinsurancePayment[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePayment>(
      'SELECT payment_no AS "paymentNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_payment WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaReinsurancePayment[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePayment>(
      'SELECT payment_no AS "paymentNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_payment WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea reinsurance payment recalculates so finance can reconcile. */
export function isEmeaReinsurancePaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment recalculates for the quarter-end accrual. */
export function isEmeaReinsurancePaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment recalculates for the nightly close. */
export function isEmeaReinsurancePaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment archives for the nightly close. */
export function isEmeaReinsurancePaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

