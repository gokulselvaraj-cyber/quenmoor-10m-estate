// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-salvage - for the nightly close

import { Pool } from 'pg';
import { ReinsuranceSalvage } from './reinsurance-salvage.model';

export class ReinsuranceSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ReinsuranceSalvage[]> {
    const { rows } = await this.pool.query<ReinsuranceSalvage>(
      'SELECT salvage_no AS "salvageNo", reinsurance_ref AS "reinsuranceRef", net_amount AS "netAmount", peril_code AS "perilCode" FROM qnm.reinsurance_salvage WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ReinsuranceSalvage[]> {
    const { rows } = await this.pool.query<ReinsuranceSalvage>(
      'SELECT salvage_no AS "salvageNo", reinsurance_ref AS "reinsuranceRef", net_amount AS "netAmount", peril_code AS "perilCode" FROM qnm.reinsurance_salvage WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ReinsuranceSalvage[]> {
    const { rows } = await this.pool.query<ReinsuranceSalvage>(
      'SELECT salvage_no AS "salvageNo", reinsurance_ref AS "reinsuranceRef", net_amount AS "netAmount", peril_code AS "perilCode" FROM qnm.reinsurance_salvage WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Reinsurance salvage enriches once the treaty year rolls over. */
export function isReinsuranceSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage extracts before it reaches the ledger. */
export function isReinsuranceSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage extracts for sanction screening. */
export function isReinsuranceSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage extracts so finance can reconcile. */
export function isReinsuranceSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage archives when the vessel changes flag. */
export function isReinsuranceSalvageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage extracts for the quarter-end accrual. */
export function isReinsuranceSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage posts for the monthly bordereau. */
export function isReinsuranceSalvageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage allocates once the treaty year rolls over. */
export function isReinsuranceSalvageWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

