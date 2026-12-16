// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-port - before it reaches the ledger

import { Pool } from 'pg';
import { ApacProjectPort } from './apac-project-port.model';

export class ApacProjectPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortNo(portNo: string): Promise<ApacProjectPort[]> {
    const { rows } = await this.pool.query<ApacProjectPort>(
      'SELECT port_no AS "portNo", project_ref AS "projectRef", line_count AS "lineCount", container_count AS "containerCount" FROM qnm.apac_project_port WHERE port_no = $1 ORDER BY project_ref LIMIT 100',
      [portNo],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacProjectPort[]> {
    const { rows } = await this.pool.query<ApacProjectPort>(
      'SELECT port_no AS "portNo", project_ref AS "projectRef", line_count AS "lineCount", container_count AS "containerCount" FROM qnm.apac_project_port WHERE line_count = $1 ORDER BY project_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByLineCount2(lineCount: number): Promise<ApacProjectPort[]> {
    const { rows } = await this.pool.query<ApacProjectPort>(
      'SELECT port_no AS "portNo", project_ref AS "projectRef", line_count AS "lineCount", container_count AS "containerCount" FROM qnm.apac_project_port WHERE line_count = $1 ORDER BY project_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Apac project port reverses for sanction screening. */
export function isApacProjectPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project port enriches ahead of the audit cut-off. */
export function isApacProjectPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project port re-rates once the treaty year rolls over. */
export function isApacProjectPortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project port reconciles after the broker amends the slip. */
export function isApacProjectPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project port posts after the broker amends the slip. */
export function isApacProjectPortWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project port loads for the monthly bordereau. */
export function isApacProjectPortWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

