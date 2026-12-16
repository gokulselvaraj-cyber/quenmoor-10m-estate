// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-payment - for the claims handler queue

import { Pool } from 'pg';
import { HullPayment } from './hull-payment.model';

export class HullPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<HullPayment[]> {
    const { rows } = await this.pool.query<HullPayment>(
      'SELECT payment_no AS "paymentNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", line_count AS "lineCount" FROM qnm.hull_payment WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<HullPayment[]> {
    const { rows } = await this.pool.query<HullPayment>(
      'SELECT payment_no AS "paymentNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", line_count AS "lineCount" FROM qnm.hull_payment WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<HullPayment[]> {
    const { rows } = await this.pool.query<HullPayment>(
      'SELECT payment_no AS "paymentNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", line_count AS "lineCount" FROM qnm.hull_payment WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Hull payment extracts when the vessel changes flag. */
export function isHullPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull payment reconciles for the monthly bordereau. */
export function isHullPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull payment posts for the nightly close. */
export function isHullPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull payment recalculates for the nightly close. */
export function isHullPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull payment enriches once the treaty year rolls over. */
export function isHullPaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull payment enriches for the monthly bordereau. */
export function isHullPaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull payment screens for the nightly close. */
export function isHullPaymentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

