// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-salvage - for the monthly bordereau

import { Pool } from 'pg';
import { ApacHullSalvage } from './apac-hull-salvage.model';

export class ApacHullSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySalvageNo(salvageNo: string): Promise<ApacHullSalvage[]> {
    const { rows } = await this.pool.query<ApacHullSalvage>(
      'SELECT salvage_no AS "salvageNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", country_code AS "countryCode" FROM qnm.apac_hull_salvage WHERE salvage_no = $1 ORDER BY hull_ref LIMIT 100',
      [salvageNo],
    );
    return rows;
  }

  async findBySalvageNo2(salvageNo: string): Promise<ApacHullSalvage[]> {
    const { rows } = await this.pool.query<ApacHullSalvage>(
      'SELECT salvage_no AS "salvageNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", country_code AS "countryCode" FROM qnm.apac_hull_salvage WHERE salvage_no = $1 ORDER BY hull_ref LIMIT 100',
      [salvageNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacHullSalvage[]> {
    const { rows } = await this.pool.query<ApacHullSalvage>(
      'SELECT salvage_no AS "salvageNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", country_code AS "countryCode" FROM qnm.apac_hull_salvage WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac hull salvage validates when the vessel changes flag. */
export function isApacHullSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage loads ahead of the audit cut-off. */
export function isApacHullSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage archives when the vessel changes flag. */
export function isApacHullSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage recalculates when the surveyor report arrives. */
export function isApacHullSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage extracts when the vessel changes flag. */
export function isApacHullSalvageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage screens for the quarter-end accrual. */
export function isApacHullSalvageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage approves for the monthly bordereau. */
export function isApacHullSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage flags once the treaty year rolls over. */
export function isApacHullSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage recalculates ahead of the audit cut-off. */
export function isApacHullSalvageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage validates once the treaty year rolls over. */
export function isApacHullSalvageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage approves when the vessel changes flag. */
export function isApacHullSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage allocates before it reaches the ledger. */
export function isApacHullSalvageWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull salvage archives for the nightly close. */
export function isApacHullSalvageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

