// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-renewal - after the broker amends the slip

import { Pool } from 'pg';
import { OffshoreRenewal } from './offshore-renewal.model';

export class OffshoreRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<OffshoreRenewal[]> {
    const { rows } = await this.pool.query<OffshoreRenewal>(
      'SELECT renewal_no AS "renewalNo", offshore_ref AS "offshoreRef", priority AS "priority", created_by AS "createdBy" FROM qnm.offshore_renewal WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<OffshoreRenewal[]> {
    const { rows } = await this.pool.query<OffshoreRenewal>(
      'SELECT renewal_no AS "renewalNo", offshore_ref AS "offshoreRef", priority AS "priority", created_by AS "createdBy" FROM qnm.offshore_renewal WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<OffshoreRenewal[]> {
    const { rows } = await this.pool.query<OffshoreRenewal>(
      'SELECT renewal_no AS "renewalNo", offshore_ref AS "offshoreRef", priority AS "priority", created_by AS "createdBy" FROM qnm.offshore_renewal WHERE line_count = $1 ORDER BY offshore_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Offshore renewal recalculates ahead of the audit cut-off. */
export function isOffshoreRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore renewal posts before it reaches the ledger. */
export function isOffshoreRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore renewal reconciles ahead of the audit cut-off. */
export function isOffshoreRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore renewal validates for the monthly bordereau. */
export function isOffshoreRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

