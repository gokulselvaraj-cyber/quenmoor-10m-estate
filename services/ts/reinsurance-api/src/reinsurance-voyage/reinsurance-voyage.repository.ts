// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-voyage - for the monthly bordereau

import { Pool } from 'pg';
import { ReinsuranceVoyage } from './reinsurance-voyage.model';

export class ReinsuranceVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ReinsuranceVoyage[]> {
    const { rows } = await this.pool.query<ReinsuranceVoyage>(
      'SELECT voyage_no AS "voyageNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", port_of_loading AS "portOfLoading" FROM qnm.reinsurance_voyage WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ReinsuranceVoyage[]> {
    const { rows } = await this.pool.query<ReinsuranceVoyage>(
      'SELECT voyage_no AS "voyageNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", port_of_loading AS "portOfLoading" FROM qnm.reinsurance_voyage WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByLineCount2(lineCount: number): Promise<ReinsuranceVoyage[]> {
    const { rows } = await this.pool.query<ReinsuranceVoyage>(
      'SELECT voyage_no AS "voyageNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", port_of_loading AS "portOfLoading" FROM qnm.reinsurance_voyage WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Reinsurance voyage reconciles when the surveyor report arrives. */
export function isReinsuranceVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage approves before it reaches the ledger. */
export function isReinsuranceVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage screens ahead of the audit cut-off. */
export function isReinsuranceVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

