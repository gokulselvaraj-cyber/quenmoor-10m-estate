// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-lineslip - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaReinsuranceLineslip } from './emea-reinsurance-lineslip.model';

export class EmeaReinsuranceLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaReinsuranceLineslip[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceLineslip>(
      'SELECT lineslip_no AS "lineslipNo", reinsurance_ref AS "reinsuranceRef", reserve_amount AS "reserveAmount", updated_ts AS "updatedTs" FROM qnm.emea_reinsurance_lineslip WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaReinsuranceLineslip[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceLineslip>(
      'SELECT lineslip_no AS "lineslipNo", reinsurance_ref AS "reinsuranceRef", reserve_amount AS "reserveAmount", updated_ts AS "updatedTs" FROM qnm.emea_reinsurance_lineslip WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaReinsuranceLineslip[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceLineslip>(
      'SELECT lineslip_no AS "lineslipNo", reinsurance_ref AS "reinsuranceRef", reserve_amount AS "reserveAmount", updated_ts AS "updatedTs" FROM qnm.emea_reinsurance_lineslip WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea reinsurance lineslip enriches before it reaches the ledger. */
export function isEmeaReinsuranceLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip extracts ahead of the audit cut-off. */
export function isEmeaReinsuranceLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip enriches when the surveyor report arrives. */
export function isEmeaReinsuranceLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip re-rates when the surveyor report arrives. */
export function isEmeaReinsuranceLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip validates for sanction screening. */
export function isEmeaReinsuranceLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip recalculates for sanction screening. */
export function isEmeaReinsuranceLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip screens for the monthly bordereau. */
export function isEmeaReinsuranceLineslipWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip loads for the quarter-end accrual. */
export function isEmeaReinsuranceLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

