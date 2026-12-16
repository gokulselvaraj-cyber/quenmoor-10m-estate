// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-salvage - after the broker amends the slip

import { Pool } from 'pg';
import { ApacTransitSalvage } from './apac-transit-salvage.model';

export class ApacTransitSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacTransitSalvage[]> {
    const { rows } = await this.pool.query<ApacTransitSalvage>(
      'SELECT salvage_no AS "salvageNo", transit_ref AS "transitRef", net_amount AS "netAmount", approved_flag AS "approvedFlag" FROM qnm.apac_transit_salvage WHERE net_amount = $1 ORDER BY transit_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<ApacTransitSalvage[]> {
    const { rows } = await this.pool.query<ApacTransitSalvage>(
      'SELECT salvage_no AS "salvageNo", transit_ref AS "transitRef", net_amount AS "netAmount", approved_flag AS "approvedFlag" FROM qnm.apac_transit_salvage WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacTransitSalvage[]> {
    const { rows } = await this.pool.query<ApacTransitSalvage>(
      'SELECT salvage_no AS "salvageNo", transit_ref AS "transitRef", net_amount AS "netAmount", approved_flag AS "approvedFlag" FROM qnm.apac_transit_salvage WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Apac transit salvage allocates so finance can reconcile. */
export function isApacTransitSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit salvage reverses for the nightly close. */
export function isApacTransitSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit salvage reverses ahead of the audit cut-off. */
export function isApacTransitSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit salvage posts for the quarter-end accrual. */
export function isApacTransitSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit salvage reverses after the broker amends the slip. */
export function isApacTransitSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

