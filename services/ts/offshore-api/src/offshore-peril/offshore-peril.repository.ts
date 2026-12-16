// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-peril - when the surveyor report arrives

import { Pool } from 'pg';
import { OffshorePeril } from './offshore-peril.model';

export class OffshorePerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<OffshorePeril[]> {
    const { rows } = await this.pool.query<OffshorePeril>(
      'SELECT peril_no AS "perilNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", container_count AS "containerCount" FROM qnm.offshore_peril WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<OffshorePeril[]> {
    const { rows } = await this.pool.query<OffshorePeril>(
      'SELECT peril_no AS "perilNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", container_count AS "containerCount" FROM qnm.offshore_peril WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<OffshorePeril[]> {
    const { rows } = await this.pool.query<OffshorePeril>(
      'SELECT peril_no AS "perilNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", container_count AS "containerCount" FROM qnm.offshore_peril WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Offshore peril validates for the nightly close. */
export function isOffshorePerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore peril re-rates ahead of the audit cut-off. */
export function isOffshorePerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore peril reports on for the nightly close. */
export function isOffshorePerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore peril enriches for the quarter-end accrual. */
export function isOffshorePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

