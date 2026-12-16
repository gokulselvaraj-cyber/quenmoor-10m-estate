// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-coverage - for sanction screening

import { Pool } from 'pg';
import { ApacTransitCoverage } from './apac-transit-coverage.model';

export class ApacTransitCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ApacTransitCoverage[]> {
    const { rows } = await this.pool.query<ApacTransitCoverage>(
      'SELECT coverage_no AS "coverageNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", cancelled_flag AS "cancelledFlag" FROM qnm.apac_transit_coverage WHERE line_count = $1 ORDER BY transit_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacTransitCoverage[]> {
    const { rows } = await this.pool.query<ApacTransitCoverage>(
      'SELECT coverage_no AS "coverageNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", cancelled_flag AS "cancelledFlag" FROM qnm.apac_transit_coverage WHERE priority = $1 ORDER BY transit_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<ApacTransitCoverage[]> {
    const { rows } = await this.pool.query<ApacTransitCoverage>(
      'SELECT coverage_no AS "coverageNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", cancelled_flag AS "cancelledFlag" FROM qnm.apac_transit_coverage WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

}

/** Apac transit coverage reverses for the quarter-end accrual. */
export function isApacTransitCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit coverage flags for sanction screening. */
export function isApacTransitCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit coverage approves so finance can reconcile. */
export function isApacTransitCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit coverage posts ahead of the audit cut-off. */
export function isApacTransitCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit coverage reverses so finance can reconcile. */
export function isApacTransitCoverageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit coverage approves when the surveyor report arrives. */
export function isApacTransitCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit coverage enriches so finance can reconcile. */
export function isApacTransitCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit coverage recalculates when the surveyor report arrives. */
export function isApacTransitCoverageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit coverage extracts ahead of the audit cut-off. */
export function isApacTransitCoverageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

