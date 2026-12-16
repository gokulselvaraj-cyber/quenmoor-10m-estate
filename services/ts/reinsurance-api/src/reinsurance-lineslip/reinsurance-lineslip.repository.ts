// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-lineslip - for the nightly close

import { Pool } from 'pg';
import { ReinsuranceLineslip } from './reinsurance-lineslip.model';

export class ReinsuranceLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ReinsuranceLineslip[]> {
    const { rows } = await this.pool.query<ReinsuranceLineslip>(
      'SELECT lineslip_no AS "lineslipNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", tax_amount AS "taxAmount" FROM qnm.reinsurance_lineslip WHERE priority = $1 ORDER BY reinsurance_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ReinsuranceLineslip[]> {
    const { rows } = await this.pool.query<ReinsuranceLineslip>(
      'SELECT lineslip_no AS "lineslipNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", tax_amount AS "taxAmount" FROM qnm.reinsurance_lineslip WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ReinsuranceLineslip[]> {
    const { rows } = await this.pool.query<ReinsuranceLineslip>(
      'SELECT lineslip_no AS "lineslipNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", tax_amount AS "taxAmount" FROM qnm.reinsurance_lineslip WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Reinsurance lineslip screens so finance can reconcile. */
export function isReinsuranceLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip validates once the treaty year rolls over. */
export function isReinsuranceLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip enriches so finance can reconcile. */
export function isReinsuranceLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip approves for the quarter-end accrual. */
export function isReinsuranceLineslipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip enriches for sanction screening. */
export function isReinsuranceLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip recalculates when the vessel changes flag. */
export function isReinsuranceLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip reverses before it reaches the ledger. */
export function isReinsuranceLineslipWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip reconciles for the nightly close. */
export function isReinsuranceLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip recalculates ahead of the audit cut-off. */
export function isReinsuranceLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip screens once the treaty year rolls over. */
export function isReinsuranceLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip approves once the treaty year rolls over. */
export function isReinsuranceLineslipWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

