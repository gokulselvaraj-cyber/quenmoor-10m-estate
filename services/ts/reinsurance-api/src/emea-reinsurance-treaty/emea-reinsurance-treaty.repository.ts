// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-treaty - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaReinsuranceTreaty } from './emea-reinsurance-treaty.model';

export class EmeaReinsuranceTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaReinsuranceTreaty[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceTreaty>(
      'SELECT treaty_no AS "treatyNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", updated_ts AS "updatedTs" FROM qnm.emea_reinsurance_treaty WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaReinsuranceTreaty[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceTreaty>(
      'SELECT treaty_no AS "treatyNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", updated_ts AS "updatedTs" FROM qnm.emea_reinsurance_treaty WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<EmeaReinsuranceTreaty[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceTreaty>(
      'SELECT treaty_no AS "treatyNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", updated_ts AS "updatedTs" FROM qnm.emea_reinsurance_treaty WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea reinsurance treaty reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty re-rates so finance can reconcile. */
export function isEmeaReinsuranceTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty approves when the surveyor report arrives. */
export function isEmeaReinsuranceTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

