// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-cession - before it reaches the ledger

import { Pool } from 'pg';
import { MarineCession } from './marine-cession.model';

export class MarineCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<MarineCession[]> {
    const { rows } = await this.pool.query<MarineCession>(
      'SELECT cession_no AS "cessionNo", marine_ref AS "marineRef", line_count AS "lineCount", created_by AS "createdBy" FROM qnm.marine_cession WHERE remarks = $1 ORDER BY marine_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<MarineCession[]> {
    const { rows } = await this.pool.query<MarineCession>(
      'SELECT cession_no AS "cessionNo", marine_ref AS "marineRef", line_count AS "lineCount", created_by AS "createdBy" FROM qnm.marine_cession WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<MarineCession[]> {
    const { rows } = await this.pool.query<MarineCession>(
      'SELECT cession_no AS "cessionNo", marine_ref AS "marineRef", line_count AS "lineCount", created_by AS "createdBy" FROM qnm.marine_cession WHERE line_count = $1 ORDER BY marine_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Marine cession approves for sanction screening. */
export function isMarineCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

