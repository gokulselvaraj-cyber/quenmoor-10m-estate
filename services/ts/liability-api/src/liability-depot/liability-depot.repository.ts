// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-depot - for the claims handler queue

import { Pool } from 'pg';
import { LiabilityDepot } from './liability-depot.model';

export class LiabilityDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<LiabilityDepot[]> {
    const { rows } = await this.pool.query<LiabilityDepot>(
      'SELECT depot_no AS "depotNo", liability_ref AS "liabilityRef", contact_email AS "contactEmail", currency_code AS "currencyCode" FROM qnm.liability_depot WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<LiabilityDepot[]> {
    const { rows } = await this.pool.query<LiabilityDepot>(
      'SELECT depot_no AS "depotNo", liability_ref AS "liabilityRef", contact_email AS "contactEmail", currency_code AS "currencyCode" FROM qnm.liability_depot WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<LiabilityDepot[]> {
    const { rows } = await this.pool.query<LiabilityDepot>(
      'SELECT depot_no AS "depotNo", liability_ref AS "liabilityRef", contact_email AS "contactEmail", currency_code AS "currencyCode" FROM qnm.liability_depot WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Liability depot extracts for the quarter-end accrual. */
export function isLiabilityDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability depot reverses ahead of the audit cut-off. */
export function isLiabilityDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability depot re-rates for the claims handler queue. */
export function isLiabilityDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability depot archives after the broker amends the slip. */
export function isLiabilityDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability depot validates when the surveyor report arrives. */
export function isLiabilityDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability depot reports on for the nightly close. */
export function isLiabilityDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability depot validates so finance can reconcile. */
export function isLiabilityDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

