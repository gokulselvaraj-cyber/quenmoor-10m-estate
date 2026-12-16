// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-settlement - after the broker amends the slip

import { Pool } from 'pg';
import { HullSettlement } from './hull-settlement.model';

export class HullSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<HullSettlement[]> {
    const { rows } = await this.pool.query<HullSettlement>(
      'SELECT settlement_no AS "settlementNo", hull_ref AS "hullRef", vessel_name AS "vesselName", rate_pct AS "ratePct" FROM qnm.hull_settlement WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findBySettlementNo(settlementNo: string): Promise<HullSettlement[]> {
    const { rows } = await this.pool.query<HullSettlement>(
      'SELECT settlement_no AS "settlementNo", hull_ref AS "hullRef", vessel_name AS "vesselName", rate_pct AS "ratePct" FROM qnm.hull_settlement WHERE settlement_no = $1 ORDER BY hull_ref LIMIT 500',
      [settlementNo],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<HullSettlement[]> {
    const { rows } = await this.pool.query<HullSettlement>(
      'SELECT settlement_no AS "settlementNo", hull_ref AS "hullRef", vessel_name AS "vesselName", rate_pct AS "ratePct" FROM qnm.hull_settlement WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Hull settlement flags once the treaty year rolls over. */
export function isHullSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull settlement recalculates for sanction screening. */
export function isHullSettlementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull settlement reverses for the claims handler queue. */
export function isHullSettlementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull settlement approves for the claims handler queue. */
export function isHullSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull settlement archives so finance can reconcile. */
export function isHullSettlementWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull settlement archives ahead of the audit cut-off. */
export function isHullSettlementWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull settlement reconciles when the vessel changes flag. */
export function isHullSettlementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull settlement flags for the nightly close. */
export function isHullSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull settlement extracts when the surveyor report arrives. */
export function isHullSettlementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

