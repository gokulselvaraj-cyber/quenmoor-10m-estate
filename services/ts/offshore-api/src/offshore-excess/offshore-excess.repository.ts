// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-excess - for the nightly close

import { Pool } from 'pg';
import { OffshoreExcess } from './offshore-excess.model';

export class OffshoreExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<OffshoreExcess[]> {
    const { rows } = await this.pool.query<OffshoreExcess>(
      'SELECT excess_no AS "excessNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", currency_code AS "currencyCode" FROM qnm.offshore_excess WHERE container_count = $1 ORDER BY offshore_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<OffshoreExcess[]> {
    const { rows } = await this.pool.query<OffshoreExcess>(
      'SELECT excess_no AS "excessNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", currency_code AS "currencyCode" FROM qnm.offshore_excess WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<OffshoreExcess[]> {
    const { rows } = await this.pool.query<OffshoreExcess>(
      'SELECT excess_no AS "excessNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", currency_code AS "currencyCode" FROM qnm.offshore_excess WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Offshore excess reconciles for sanction screening. */
export function isOffshoreExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore excess reports on when the vessel changes flag. */
export function isOffshoreExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess posts for the quarter-end accrual. */
export function isOffshoreExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore excess allocates before it reaches the ledger. */
export function isOffshoreExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess validates for the claims handler queue. */
export function isOffshoreExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore excess recalculates for the nightly close. */
export function isOffshoreExcessWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess flags for the monthly bordereau. */
export function isOffshoreExcessWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore excess posts when the vessel changes flag. */
export function isOffshoreExcessWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess loads before it reaches the ledger. */
export function isOffshoreExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

