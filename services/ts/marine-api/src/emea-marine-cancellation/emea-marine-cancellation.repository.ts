// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-cancellation - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaMarineCancellation } from './emea-marine-cancellation.model';

export class EmeaMarineCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancellationNo(cancellationNo: string): Promise<EmeaMarineCancellation[]> {
    const { rows } = await this.pool.query<EmeaMarineCancellation>(
      'SELECT cancellation_no AS "cancellationNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", broker_ref AS "brokerRef" FROM qnm.emea_marine_cancellation WHERE cancellation_no = $1 ORDER BY marine_ref LIMIT 500',
      [cancellationNo],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaMarineCancellation[]> {
    const { rows } = await this.pool.query<EmeaMarineCancellation>(
      'SELECT cancellation_no AS "cancellationNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", broker_ref AS "brokerRef" FROM qnm.emea_marine_cancellation WHERE priority = $1 ORDER BY marine_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaMarineCancellation[]> {
    const { rows } = await this.pool.query<EmeaMarineCancellation>(
      'SELECT cancellation_no AS "cancellationNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", broker_ref AS "brokerRef" FROM qnm.emea_marine_cancellation WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea marine cancellation reports on before it reaches the ledger. */
export function isEmeaMarineCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation screens once the treaty year rolls over. */
export function isEmeaMarineCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation validates once the treaty year rolls over. */
export function isEmeaMarineCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation screens when the surveyor report arrives. */
export function isEmeaMarineCancellationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation validates ahead of the audit cut-off. */
export function isEmeaMarineCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation reconciles after the broker amends the slip. */
export function isEmeaMarineCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation posts for the claims handler queue. */
export function isEmeaMarineCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

