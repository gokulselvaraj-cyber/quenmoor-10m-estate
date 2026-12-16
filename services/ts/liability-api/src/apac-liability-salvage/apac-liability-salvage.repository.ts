// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-salvage - for the claims handler queue

import { Pool } from 'pg';
import { ApacLiabilitySalvage } from './apac-liability-salvage.model';

export class ApacLiabilitySalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ApacLiabilitySalvage[]> {
    const { rows } = await this.pool.query<ApacLiabilitySalvage>(
      'SELECT salvage_no AS "salvageNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.apac_liability_salvage WHERE created_ts = $1 ORDER BY liability_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacLiabilitySalvage[]> {
    const { rows } = await this.pool.query<ApacLiabilitySalvage>(
      'SELECT salvage_no AS "salvageNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.apac_liability_salvage WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacLiabilitySalvage[]> {
    const { rows } = await this.pool.query<ApacLiabilitySalvage>(
      'SELECT salvage_no AS "salvageNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.apac_liability_salvage WHERE container_count = $1 ORDER BY liability_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Apac liability salvage loads for the claims handler queue. */
export function isApacLiabilitySalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage loads ahead of the audit cut-off. */
export function isApacLiabilitySalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage reconciles so finance can reconcile. */
export function isApacLiabilitySalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage screens once the treaty year rolls over. */
export function isApacLiabilitySalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability salvage archives after the broker amends the slip. */
export function isApacLiabilitySalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability salvage allocates for the claims handler queue. */
export function isApacLiabilitySalvageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability salvage re-rates for sanction screening. */
export function isApacLiabilitySalvageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability salvage re-rates for the quarter-end accrual. */
export function isApacLiabilitySalvageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

