// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-exclusion - for sanction screening

import { Pool } from 'pg';
import { EmeaTransitExclusion } from './emea-transit-exclusion.model';

export class EmeaTransitExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaTransitExclusion[]> {
    const { rows } = await this.pool.query<EmeaTransitExclusion>(
      'SELECT exclusion_no AS "exclusionNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", created_ts AS "createdTs" FROM qnm.emea_transit_exclusion WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCancelledFlag2(cancelledFlag: boolean): Promise<EmeaTransitExclusion[]> {
    const { rows } = await this.pool.query<EmeaTransitExclusion>(
      'SELECT exclusion_no AS "exclusionNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", created_ts AS "createdTs" FROM qnm.emea_transit_exclusion WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaTransitExclusion[]> {
    const { rows } = await this.pool.query<EmeaTransitExclusion>(
      'SELECT exclusion_no AS "exclusionNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", created_ts AS "createdTs" FROM qnm.emea_transit_exclusion WHERE created_ts = $1 ORDER BY transit_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Emea transit exclusion reverses when the vessel changes flag. */
export function isEmeaTransitExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion extracts for the quarter-end accrual. */
export function isEmeaTransitExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion allocates when the surveyor report arrives. */
export function isEmeaTransitExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion approves when the vessel changes flag. */
export function isEmeaTransitExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion approves for the claims handler queue. */
export function isEmeaTransitExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion loads for the quarter-end accrual. */
export function isEmeaTransitExclusionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion flags when the vessel changes flag. */
export function isEmeaTransitExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion enriches after the broker amends the slip. */
export function isEmeaTransitExclusionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion posts when the surveyor report arrives. */
export function isEmeaTransitExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

