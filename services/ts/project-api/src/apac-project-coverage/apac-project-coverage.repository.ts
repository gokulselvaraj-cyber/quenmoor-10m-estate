// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-coverage - for the claims handler queue

import { Pool } from 'pg';
import { ApacProjectCoverage } from './apac-project-coverage.model';

export class ApacProjectCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ApacProjectCoverage[]> {
    const { rows } = await this.pool.query<ApacProjectCoverage>(
      'SELECT coverage_no AS "coverageNo", project_ref AS "projectRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.apac_project_coverage WHERE line_count = $1 ORDER BY project_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacProjectCoverage[]> {
    const { rows } = await this.pool.query<ApacProjectCoverage>(
      'SELECT coverage_no AS "coverageNo", project_ref AS "projectRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.apac_project_coverage WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacProjectCoverage[]> {
    const { rows } = await this.pool.query<ApacProjectCoverage>(
      'SELECT coverage_no AS "coverageNo", project_ref AS "projectRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.apac_project_coverage WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Apac project coverage enriches before it reaches the ledger. */
export function isApacProjectCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage loads so finance can reconcile. */
export function isApacProjectCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage reverses before it reaches the ledger. */
export function isApacProjectCoverageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project coverage approves ahead of the audit cut-off. */
export function isApacProjectCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project coverage posts for sanction screening. */
export function isApacProjectCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project coverage archives ahead of the audit cut-off. */
export function isApacProjectCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage reverses after the broker amends the slip. */
export function isApacProjectCoverageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project coverage reverses after the broker amends the slip. */
export function isApacProjectCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

