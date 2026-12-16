// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-binder - for the nightly close

import { Pool } from 'pg';
import { ApacReinsuranceBinder } from './apac-reinsurance-binder.model';

export class ApacReinsuranceBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacReinsuranceBinder[]> {
    const { rows } = await this.pool.query<ApacReinsuranceBinder>(
      'SELECT binder_no AS "binderNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", country_code AS "countryCode" FROM qnm.apac_reinsurance_binder WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacReinsuranceBinder[]> {
    const { rows } = await this.pool.query<ApacReinsuranceBinder>(
      'SELECT binder_no AS "binderNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", country_code AS "countryCode" FROM qnm.apac_reinsurance_binder WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacReinsuranceBinder[]> {
    const { rows } = await this.pool.query<ApacReinsuranceBinder>(
      'SELECT binder_no AS "binderNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", country_code AS "countryCode" FROM qnm.apac_reinsurance_binder WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Apac reinsurance binder reports on so finance can reconcile. */
export function isApacReinsuranceBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder reverses when the surveyor report arrives. */
export function isApacReinsuranceBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder recalculates for the quarter-end accrual. */
export function isApacReinsuranceBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder extracts once the treaty year rolls over. */
export function isApacReinsuranceBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder loads when the surveyor report arrives. */
export function isApacReinsuranceBinderWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder re-rates ahead of the audit cut-off. */
export function isApacReinsuranceBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder archives for sanction screening. */
export function isApacReinsuranceBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

