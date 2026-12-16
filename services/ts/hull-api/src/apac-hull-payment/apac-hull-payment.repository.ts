// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-payment - for the nightly close

import { Pool } from 'pg';
import { ApacHullPayment } from './apac-hull-payment.model';

export class ApacHullPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacHullPayment[]> {
    const { rows } = await this.pool.query<ApacHullPayment>(
      'SELECT payment_no AS "paymentNo", hull_ref AS "hullRef", lien_flag AS "lienFlag", cancelled_flag AS "cancelledFlag" FROM qnm.apac_hull_payment WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCancelledFlag2(cancelledFlag: boolean): Promise<ApacHullPayment[]> {
    const { rows } = await this.pool.query<ApacHullPayment>(
      'SELECT payment_no AS "paymentNo", hull_ref AS "hullRef", lien_flag AS "lienFlag", cancelled_flag AS "cancelledFlag" FROM qnm.apac_hull_payment WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacHullPayment[]> {
    const { rows } = await this.pool.query<ApacHullPayment>(
      'SELECT payment_no AS "paymentNo", hull_ref AS "hullRef", lien_flag AS "lienFlag", cancelled_flag AS "cancelledFlag" FROM qnm.apac_hull_payment WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Apac hull payment loads for the nightly close. */
export function isApacHullPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull payment recalculates once the treaty year rolls over. */
export function isApacHullPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull payment reports on for the monthly bordereau. */
export function isApacHullPaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull payment loads before it reaches the ledger. */
export function isApacHullPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull payment approves for sanction screening. */
export function isApacHullPaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull payment reports on for the monthly bordereau. */
export function isApacHullPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull payment flags after the broker amends the slip. */
export function isApacHullPaymentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull payment enriches for the nightly close. */
export function isApacHullPaymentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull payment allocates when the surveyor report arrives. */
export function isApacHullPaymentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull payment extracts after the broker amends the slip. */
export function isApacHullPaymentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull payment reconciles when the surveyor report arrives. */
export function isApacHullPaymentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

