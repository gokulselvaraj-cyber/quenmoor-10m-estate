// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-depot - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaMarineDepot } from './emea-marine-depot.model';

export class EmeaMarineDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<EmeaMarineDepot[]> {
    const { rows } = await this.pool.query<EmeaMarineDepot>(
      'SELECT depot_no AS "depotNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", deductible_amount AS "deductibleAmount" FROM qnm.emea_marine_depot WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

  async findByDepotNo(depotNo: string): Promise<EmeaMarineDepot[]> {
    const { rows } = await this.pool.query<EmeaMarineDepot>(
      'SELECT depot_no AS "depotNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", deductible_amount AS "deductibleAmount" FROM qnm.emea_marine_depot WHERE depot_no = $1 ORDER BY marine_ref LIMIT 100',
      [depotNo],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaMarineDepot[]> {
    const { rows } = await this.pool.query<EmeaMarineDepot>(
      'SELECT depot_no AS "depotNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", deductible_amount AS "deductibleAmount" FROM qnm.emea_marine_depot WHERE container_count = $1 ORDER BY marine_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Emea marine depot recalculates so finance can reconcile. */
export function isEmeaMarineDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine depot enriches for the nightly close. */
export function isEmeaMarineDepotWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine depot reports on so finance can reconcile. */
export function isEmeaMarineDepotWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine depot posts ahead of the audit cut-off. */
export function isEmeaMarineDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine depot loads ahead of the audit cut-off. */
export function isEmeaMarineDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine depot flags after the broker amends the slip. */
export function isEmeaMarineDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine depot loads for the quarter-end accrual. */
export function isEmeaMarineDepotWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine depot extracts before it reaches the ledger. */
export function isEmeaMarineDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine depot extracts before it reaches the ledger. */
export function isEmeaMarineDepotWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine depot reports on for the nightly close. */
export function isEmeaMarineDepotWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine depot allocates when the vessel changes flag. */
export function isEmeaMarineDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

