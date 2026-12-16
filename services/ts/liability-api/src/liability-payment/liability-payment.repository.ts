// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-payment - for the claims handler queue

import { Pool } from 'pg';
import { LiabilityPayment } from './liability-payment.model';

export class LiabilityPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<LiabilityPayment[]> {
    const { rows } = await this.pool.query<LiabilityPayment>(
      'SELECT payment_no AS "paymentNo", liability_ref AS "liabilityRef", treaty_ref AS "treatyRef", container_count AS "containerCount" FROM qnm.liability_payment WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<LiabilityPayment[]> {
    const { rows } = await this.pool.query<LiabilityPayment>(
      'SELECT payment_no AS "paymentNo", liability_ref AS "liabilityRef", treaty_ref AS "treatyRef", container_count AS "containerCount" FROM qnm.liability_payment WHERE container_count = $1 ORDER BY liability_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<LiabilityPayment[]> {
    const { rows } = await this.pool.query<LiabilityPayment>(
      'SELECT payment_no AS "paymentNo", liability_ref AS "liabilityRef", treaty_ref AS "treatyRef", container_count AS "containerCount" FROM qnm.liability_payment WHERE treaty_ref = $1 ORDER BY liability_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Liability payment reports on when the vessel changes flag. */
export function isLiabilityPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability payment re-rates for sanction screening. */
export function isLiabilityPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability payment validates for the nightly close. */
export function isLiabilityPaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

