// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-accumulation - so finance can reconcile

import { Pool } from 'pg';
import { ReinsuranceAccumulation } from './reinsurance-accumulation.model';

export class ReinsuranceAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ReinsuranceAccumulation[]> {
    const { rows } = await this.pool.query<ReinsuranceAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", treaty_ref AS "treatyRef" FROM qnm.reinsurance_accumulation WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ReinsuranceAccumulation[]> {
    const { rows } = await this.pool.query<ReinsuranceAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", treaty_ref AS "treatyRef" FROM qnm.reinsurance_accumulation WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<ReinsuranceAccumulation[]> {
    const { rows } = await this.pool.query<ReinsuranceAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", treaty_ref AS "treatyRef" FROM qnm.reinsurance_accumulation WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Reinsurance accumulation allocates for the quarter-end accrual. */
export function isReinsuranceAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation recalculates for the claims handler queue. */
export function isReinsuranceAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation reports on before it reaches the ledger. */
export function isReinsuranceAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation approves for sanction screening. */
export function isReinsuranceAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation re-rates when the vessel changes flag. */
export function isReinsuranceAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation reports on for the nightly close. */
export function isReinsuranceAccumulationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation reconciles once the treaty year rolls over. */
export function isReinsuranceAccumulationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation screens for the monthly bordereau. */
export function isReinsuranceAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation reconciles when the vessel changes flag. */
export function isReinsuranceAccumulationWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation screens for the claims handler queue. */
export function isReinsuranceAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

