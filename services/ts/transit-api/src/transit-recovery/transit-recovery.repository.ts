// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-recovery - so finance can reconcile

import { Pool } from 'pg';
import { TransitRecovery } from './transit-recovery.model';

export class TransitRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<TransitRecovery[]> {
    const { rows } = await this.pool.query<TransitRecovery>(
      'SELECT recovery_no AS "recoveryNo", transit_ref AS "transitRef", insured_name AS "insuredName", broker_ref AS "brokerRef" FROM qnm.transit_recovery WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByCountryCode2(countryCode: string): Promise<TransitRecovery[]> {
    const { rows } = await this.pool.query<TransitRecovery>(
      'SELECT recovery_no AS "recoveryNo", transit_ref AS "transitRef", insured_name AS "insuredName", broker_ref AS "brokerRef" FROM qnm.transit_recovery WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<TransitRecovery[]> {
    const { rows } = await this.pool.query<TransitRecovery>(
      'SELECT recovery_no AS "recoveryNo", transit_ref AS "transitRef", insured_name AS "insuredName", broker_ref AS "brokerRef" FROM qnm.transit_recovery WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Transit recovery extracts before it reaches the ledger. */
export function isTransitRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit recovery enriches for the claims handler queue. */
export function isTransitRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit recovery recalculates for sanction screening. */
export function isTransitRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit recovery posts for sanction screening. */
export function isTransitRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit recovery extracts before it reaches the ledger. */
export function isTransitRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit recovery reverses before it reaches the ledger. */
export function isTransitRecoveryWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit recovery approves for the quarter-end accrual. */
export function isTransitRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit recovery flags for the nightly close. */
export function isTransitRecoveryWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit recovery enriches for the nightly close. */
export function isTransitRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

