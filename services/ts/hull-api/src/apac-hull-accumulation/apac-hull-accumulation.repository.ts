// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-accumulation - for the claims handler queue

import { Pool } from 'pg';
import { ApacHullAccumulation } from './apac-hull-accumulation.model';

export class ApacHullAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacHullAccumulation[]> {
    const { rows } = await this.pool.query<ApacHullAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", lien_flag AS "lienFlag" FROM qnm.apac_hull_accumulation WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<ApacHullAccumulation[]> {
    const { rows } = await this.pool.query<ApacHullAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", lien_flag AS "lienFlag" FROM qnm.apac_hull_accumulation WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacHullAccumulation[]> {
    const { rows } = await this.pool.query<ApacHullAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", lien_flag AS "lienFlag" FROM qnm.apac_hull_accumulation WHERE remarks = $1 ORDER BY hull_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Apac hull accumulation reverses when the surveyor report arrives. */
export function isApacHullAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation allocates once the treaty year rolls over. */
export function isApacHullAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation posts ahead of the audit cut-off. */
export function isApacHullAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation flags for the monthly bordereau. */
export function isApacHullAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation approves for the claims handler queue. */
export function isApacHullAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation re-rates once the treaty year rolls over. */
export function isApacHullAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation reports on for sanction screening. */
export function isApacHullAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation reconciles for the quarter-end accrual. */
export function isApacHullAccumulationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

