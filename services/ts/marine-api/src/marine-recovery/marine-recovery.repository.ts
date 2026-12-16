// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-recovery - for the monthly bordereau

import { Pool } from 'pg';
import { MarineRecovery } from './marine-recovery.model';

export class MarineRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<MarineRecovery[]> {
    const { rows } = await this.pool.query<MarineRecovery>(
      'SELECT recovery_no AS "recoveryNo", marine_ref AS "marineRef", remarks AS "remarks", broker_ref AS "brokerRef" FROM qnm.marine_recovery WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<MarineRecovery[]> {
    const { rows } = await this.pool.query<MarineRecovery>(
      'SELECT recovery_no AS "recoveryNo", marine_ref AS "marineRef", remarks AS "remarks", broker_ref AS "brokerRef" FROM qnm.marine_recovery WHERE port_of_loading = $1 ORDER BY marine_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<MarineRecovery[]> {
    const { rows } = await this.pool.query<MarineRecovery>(
      'SELECT recovery_no AS "recoveryNo", marine_ref AS "marineRef", remarks AS "remarks", broker_ref AS "brokerRef" FROM qnm.marine_recovery WHERE currency_code = $1 ORDER BY marine_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Marine recovery archives when the surveyor report arrives. */
export function isMarineRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine recovery loads when the surveyor report arrives. */
export function isMarineRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine recovery extracts after the broker amends the slip. */
export function isMarineRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine recovery reconciles so finance can reconcile. */
export function isMarineRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine recovery allocates for the claims handler queue. */
export function isMarineRecoveryWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

