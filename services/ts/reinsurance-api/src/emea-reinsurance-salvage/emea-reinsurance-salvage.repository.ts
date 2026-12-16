// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-salvage - for the claims handler queue

import { Pool } from 'pg';
import { EmeaReinsuranceSalvage } from './emea-reinsurance-salvage.model';

export class EmeaReinsuranceSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySalvageNo(salvageNo: string): Promise<EmeaReinsuranceSalvage[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceSalvage>(
      'SELECT salvage_no AS "salvageNo", reinsurance_ref AS "reinsuranceRef", net_amount AS "netAmount", created_ts AS "createdTs" FROM qnm.emea_reinsurance_salvage WHERE salvage_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [salvageNo],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaReinsuranceSalvage[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceSalvage>(
      'SELECT salvage_no AS "salvageNo", reinsurance_ref AS "reinsuranceRef", net_amount AS "netAmount", created_ts AS "createdTs" FROM qnm.emea_reinsurance_salvage WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaReinsuranceSalvage[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceSalvage>(
      'SELECT salvage_no AS "salvageNo", reinsurance_ref AS "reinsuranceRef", net_amount AS "netAmount", created_ts AS "createdTs" FROM qnm.emea_reinsurance_salvage WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Emea reinsurance salvage archives after the broker amends the slip. */
export function isEmeaReinsuranceSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage recalculates so finance can reconcile. */
export function isEmeaReinsuranceSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage reverses after the broker amends the slip. */
export function isEmeaReinsuranceSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage screens for sanction screening. */
export function isEmeaReinsuranceSalvageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage archives once the treaty year rolls over. */
export function isEmeaReinsuranceSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage reports on for the claims handler queue. */
export function isEmeaReinsuranceSalvageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage validates before it reaches the ledger. */
export function isEmeaReinsuranceSalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage posts when the surveyor report arrives. */
export function isEmeaReinsuranceSalvageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage extracts ahead of the audit cut-off. */
export function isEmeaReinsuranceSalvageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage validates once the treaty year rolls over. */
export function isEmeaReinsuranceSalvageWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

