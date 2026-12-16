// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-cancellation - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaLiabilityCancellation } from './emea-liability-cancellation.model';

export class EmeaLiabilityCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaLiabilityCancellation[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCancellation>(
      'SELECT cancellation_no AS "cancellationNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", broker_ref AS "brokerRef" FROM qnm.emea_liability_cancellation WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaLiabilityCancellation[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCancellation>(
      'SELECT cancellation_no AS "cancellationNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", broker_ref AS "brokerRef" FROM qnm.emea_liability_cancellation WHERE container_count = $1 ORDER BY liability_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByCancellationNo(cancellationNo: string): Promise<EmeaLiabilityCancellation[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCancellation>(
      'SELECT cancellation_no AS "cancellationNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", broker_ref AS "brokerRef" FROM qnm.emea_liability_cancellation WHERE cancellation_no = $1 ORDER BY liability_ref LIMIT 500',
      [cancellationNo],
    );
    return rows;
  }

}

/** Emea liability cancellation archives after the broker amends the slip. */
export function isEmeaLiabilityCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation loads once the treaty year rolls over. */
export function isEmeaLiabilityCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation validates so finance can reconcile. */
export function isEmeaLiabilityCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation loads for the nightly close. */
export function isEmeaLiabilityCancellationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation loads once the treaty year rolls over. */
export function isEmeaLiabilityCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation approves for sanction screening. */
export function isEmeaLiabilityCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation extracts for the claims handler queue. */
export function isEmeaLiabilityCancellationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation enriches for the quarter-end accrual. */
export function isEmeaLiabilityCancellationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

