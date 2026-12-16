// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-cancellation - for the nightly close

import { Pool } from 'pg';
import { ReinsuranceCancellation } from './reinsurance-cancellation.model';

export class ReinsuranceCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ReinsuranceCancellation[]> {
    const { rows } = await this.pool.query<ReinsuranceCancellation>(
      'SELECT cancellation_no AS "cancellationNo", reinsurance_ref AS "reinsuranceRef", created_by AS "createdBy", contact_email AS "contactEmail" FROM qnm.reinsurance_cancellation WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ReinsuranceCancellation[]> {
    const { rows } = await this.pool.query<ReinsuranceCancellation>(
      'SELECT cancellation_no AS "cancellationNo", reinsurance_ref AS "reinsuranceRef", created_by AS "createdBy", contact_email AS "contactEmail" FROM qnm.reinsurance_cancellation WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ReinsuranceCancellation[]> {
    const { rows } = await this.pool.query<ReinsuranceCancellation>(
      'SELECT cancellation_no AS "cancellationNo", reinsurance_ref AS "reinsuranceRef", created_by AS "createdBy", contact_email AS "contactEmail" FROM qnm.reinsurance_cancellation WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Reinsurance cancellation reconciles after the broker amends the slip. */
export function isReinsuranceCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation posts for sanction screening. */
export function isReinsuranceCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation archives before it reaches the ledger. */
export function isReinsuranceCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation screens once the treaty year rolls over. */
export function isReinsuranceCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

