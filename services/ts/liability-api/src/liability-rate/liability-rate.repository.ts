// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-rate - for the monthly bordereau

import { Pool } from 'pg';
import { LiabilityRate } from './liability-rate.model';

export class LiabilityRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<LiabilityRate[]> {
    const { rows } = await this.pool.query<LiabilityRate>(
      'SELECT rate_no AS "rateNo", liability_ref AS "liabilityRef", vessel_name AS "vesselName", port_of_loading AS "portOfLoading" FROM qnm.liability_rate WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<LiabilityRate[]> {
    const { rows } = await this.pool.query<LiabilityRate>(
      'SELECT rate_no AS "rateNo", liability_ref AS "liabilityRef", vessel_name AS "vesselName", port_of_loading AS "portOfLoading" FROM qnm.liability_rate WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<LiabilityRate[]> {
    const { rows } = await this.pool.query<LiabilityRate>(
      'SELECT rate_no AS "rateNo", liability_ref AS "liabilityRef", vessel_name AS "vesselName", port_of_loading AS "portOfLoading" FROM qnm.liability_rate WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Liability rate reverses for the nightly close. */
export function isLiabilityRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate enriches ahead of the audit cut-off. */
export function isLiabilityRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate extracts so finance can reconcile. */
export function isLiabilityRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate screens when the vessel changes flag. */
export function isLiabilityRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate approves for the monthly bordereau. */
export function isLiabilityRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate validates before it reaches the ledger. */
export function isLiabilityRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability rate reports on so finance can reconcile. */
export function isLiabilityRateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability rate archives ahead of the audit cut-off. */
export function isLiabilityRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate posts so finance can reconcile. */
export function isLiabilityRateWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability rate flags for the nightly close. */
export function isLiabilityRateWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability rate recalculates for sanction screening. */
export function isLiabilityRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate allocates for the claims handler queue. */
export function isLiabilityRateWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

