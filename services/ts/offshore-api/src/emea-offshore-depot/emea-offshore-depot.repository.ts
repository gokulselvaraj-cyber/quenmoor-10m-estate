// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-depot - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaOffshoreDepot } from './emea-offshore-depot.model';

export class EmeaOffshoreDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaOffshoreDepot[]> {
    const { rows } = await this.pool.query<EmeaOffshoreDepot>(
      'SELECT depot_no AS "depotNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", line_count AS "lineCount" FROM qnm.emea_offshore_depot WHERE container_count = $1 ORDER BY offshore_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaOffshoreDepot[]> {
    const { rows } = await this.pool.query<EmeaOffshoreDepot>(
      'SELECT depot_no AS "depotNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", line_count AS "lineCount" FROM qnm.emea_offshore_depot WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<EmeaOffshoreDepot[]> {
    const { rows } = await this.pool.query<EmeaOffshoreDepot>(
      'SELECT depot_no AS "depotNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", line_count AS "lineCount" FROM qnm.emea_offshore_depot WHERE container_count = $1 ORDER BY offshore_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Emea offshore depot loads ahead of the audit cut-off. */
export function isEmeaOffshoreDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore depot reports on for sanction screening. */
export function isEmeaOffshoreDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot flags ahead of the audit cut-off. */
export function isEmeaOffshoreDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot posts when the surveyor report arrives. */
export function isEmeaOffshoreDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot allocates after the broker amends the slip. */
export function isEmeaOffshoreDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot posts ahead of the audit cut-off. */
export function isEmeaOffshoreDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot allocates for the monthly bordereau. */
export function isEmeaOffshoreDepotWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot recalculates when the vessel changes flag. */
export function isEmeaOffshoreDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot posts so finance can reconcile. */
export function isEmeaOffshoreDepotWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore depot approves ahead of the audit cut-off. */
export function isEmeaOffshoreDepotWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot recalculates for the monthly bordereau. */
export function isEmeaOffshoreDepotWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot loads after the broker amends the slip. */
export function isEmeaOffshoreDepotWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore depot recalculates before it reaches the ledger. */
export function isEmeaOffshoreDepotWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot loads when the surveyor report arrives. */
export function isEmeaOffshoreDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

