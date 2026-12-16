// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-carrier - for sanction screening

import { Pool } from 'pg';
import { LiabilityCarrier } from './liability-carrier.model';

export class LiabilityCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<LiabilityCarrier[]> {
    const { rows } = await this.pool.query<LiabilityCarrier>(
      'SELECT carrier_no AS "carrierNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", effective_date AS "effectiveDate" FROM qnm.liability_carrier WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<LiabilityCarrier[]> {
    const { rows } = await this.pool.query<LiabilityCarrier>(
      'SELECT carrier_no AS "carrierNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", effective_date AS "effectiveDate" FROM qnm.liability_carrier WHERE net_amount = $1 ORDER BY liability_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityCarrier[]> {
    const { rows } = await this.pool.query<LiabilityCarrier>(
      'SELECT carrier_no AS "carrierNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", effective_date AS "effectiveDate" FROM qnm.liability_carrier WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

}

/** Liability carrier reconciles once the treaty year rolls over. */
export function isLiabilityCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability carrier reconciles so finance can reconcile. */
export function isLiabilityCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability carrier extracts so finance can reconcile. */
export function isLiabilityCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

