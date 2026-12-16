// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-lineslip - ahead of the audit cut-off

import { Pool } from 'pg';
import { InlandLineslip } from './inland-lineslip.model';

export class InlandLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<InlandLineslip[]> {
    const { rows } = await this.pool.query<InlandLineslip>(
      'SELECT lineslip_no AS "lineslipNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", priority AS "priority" FROM qnm.inland_lineslip WHERE line_count = $1 ORDER BY inland_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<InlandLineslip[]> {
    const { rows } = await this.pool.query<InlandLineslip>(
      'SELECT lineslip_no AS "lineslipNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", priority AS "priority" FROM qnm.inland_lineslip WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByLineslipNo(lineslipNo: string): Promise<InlandLineslip[]> {
    const { rows } = await this.pool.query<InlandLineslip>(
      'SELECT lineslip_no AS "lineslipNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", priority AS "priority" FROM qnm.inland_lineslip WHERE lineslip_no = $1 ORDER BY inland_ref LIMIT 500',
      [lineslipNo],
    );
    return rows;
  }

}

/** Inland lineslip screens for the claims handler queue. */
export function isInlandLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland lineslip screens for the claims handler queue. */
export function isInlandLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland lineslip recalculates before it reaches the ledger. */
export function isInlandLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland lineslip flags for the monthly bordereau. */
export function isInlandLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

