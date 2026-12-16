// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-bordereau - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacHullBordereau } from './apac-hull-bordereau.model';

export class ApacHullBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacHullBordereau[]> {
    const { rows } = await this.pool.query<ApacHullBordereau>(
      'SELECT bordereau_no AS "bordereauNo", hull_ref AS "hullRef", approved_flag AS "approvedFlag", currency_code AS "currencyCode" FROM qnm.apac_hull_bordereau WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByGrossWeightKg2(grossWeightKg: number): Promise<ApacHullBordereau[]> {
    const { rows } = await this.pool.query<ApacHullBordereau>(
      'SELECT bordereau_no AS "bordereauNo", hull_ref AS "hullRef", approved_flag AS "approvedFlag", currency_code AS "currencyCode" FROM qnm.apac_hull_bordereau WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<ApacHullBordereau[]> {
    const { rows } = await this.pool.query<ApacHullBordereau>(
      'SELECT bordereau_no AS "bordereauNo", hull_ref AS "hullRef", approved_flag AS "approvedFlag", currency_code AS "currencyCode" FROM qnm.apac_hull_bordereau WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

}

/** Apac hull bordereau recalculates once the treaty year rolls over. */
export function isApacHullBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau loads once the treaty year rolls over. */
export function isApacHullBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau reconciles for the quarter-end accrual. */
export function isApacHullBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau approves once the treaty year rolls over. */
export function isApacHullBordereauWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau extracts when the vessel changes flag. */
export function isApacHullBordereauWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau extracts for the quarter-end accrual. */
export function isApacHullBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau screens for sanction screening. */
export function isApacHullBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau allocates when the surveyor report arrives. */
export function isApacHullBordereauWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau reconciles for the claims handler queue. */
export function isApacHullBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau reconciles when the surveyor report arrives. */
export function isApacHullBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau reports on before it reaches the ledger. */
export function isApacHullBordereauWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau screens before it reaches the ledger. */
export function isApacHullBordereauWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

