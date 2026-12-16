// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-exclusion - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacInlandExclusion } from './apac-inland-exclusion.model';

export class ApacInlandExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<ApacInlandExclusion[]> {
    const { rows } = await this.pool.query<ApacInlandExclusion>(
      'SELECT exclusion_no AS "exclusionNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.apac_inland_exclusion WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacInlandExclusion[]> {
    const { rows } = await this.pool.query<ApacInlandExclusion>(
      'SELECT exclusion_no AS "exclusionNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.apac_inland_exclusion WHERE rate_pct = $1 ORDER BY inland_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacInlandExclusion[]> {
    const { rows } = await this.pool.query<ApacInlandExclusion>(
      'SELECT exclusion_no AS "exclusionNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.apac_inland_exclusion WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac inland exclusion archives when the vessel changes flag. */
export function isApacInlandExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion allocates so finance can reconcile. */
export function isApacInlandExclusionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion reconciles for the claims handler queue. */
export function isApacInlandExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion enriches for the monthly bordereau. */
export function isApacInlandExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion validates for the monthly bordereau. */
export function isApacInlandExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion flags ahead of the audit cut-off. */
export function isApacInlandExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion recalculates when the vessel changes flag. */
export function isApacInlandExclusionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion approves for sanction screening. */
export function isApacInlandExclusionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion extracts for sanction screening. */
export function isApacInlandExclusionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

