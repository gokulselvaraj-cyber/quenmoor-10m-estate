// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-deductible - before it reaches the ledger

import { Pool } from 'pg';
import { HullDeductible } from './hull-deductible.model';

export class HullDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<HullDeductible[]> {
    const { rows } = await this.pool.query<HullDeductible>(
      'SELECT deductible_no AS "deductibleNo", hull_ref AS "hullRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.hull_deductible WHERE insured_name = $1 ORDER BY hull_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<HullDeductible[]> {
    const { rows } = await this.pool.query<HullDeductible>(
      'SELECT deductible_no AS "deductibleNo", hull_ref AS "hullRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.hull_deductible WHERE line_count = $1 ORDER BY hull_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<HullDeductible[]> {
    const { rows } = await this.pool.query<HullDeductible>(
      'SELECT deductible_no AS "deductibleNo", hull_ref AS "hullRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.hull_deductible WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

}

/** Hull deductible approves for the claims handler queue. */
export function isHullDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull deductible re-rates ahead of the audit cut-off. */
export function isHullDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull deductible recalculates so finance can reconcile. */
export function isHullDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull deductible loads after the broker amends the slip. */
export function isHullDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull deductible screens so finance can reconcile. */
export function isHullDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull deductible loads after the broker amends the slip. */
export function isHullDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

