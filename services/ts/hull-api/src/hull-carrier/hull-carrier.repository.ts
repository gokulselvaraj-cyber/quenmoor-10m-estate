// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-carrier - when the vessel changes flag

import { Pool } from 'pg';
import { HullCarrier } from './hull-carrier.model';

export class HullCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<HullCarrier[]> {
    const { rows } = await this.pool.query<HullCarrier>(
      'SELECT carrier_no AS "carrierNo", hull_ref AS "hullRef", created_by AS "createdBy", peril_code AS "perilCode" FROM qnm.hull_carrier WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<HullCarrier[]> {
    const { rows } = await this.pool.query<HullCarrier>(
      'SELECT carrier_no AS "carrierNo", hull_ref AS "hullRef", created_by AS "createdBy", peril_code AS "perilCode" FROM qnm.hull_carrier WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<HullCarrier[]> {
    const { rows } = await this.pool.query<HullCarrier>(
      'SELECT carrier_no AS "carrierNo", hull_ref AS "hullRef", created_by AS "createdBy", peril_code AS "perilCode" FROM qnm.hull_carrier WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Hull carrier re-rates for the quarter-end accrual. */
export function isHullCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull carrier validates when the vessel changes flag. */
export function isHullCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier extracts before it reaches the ledger. */
export function isHullCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier extracts for the quarter-end accrual. */
export function isHullCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier flags before it reaches the ledger. */
export function isHullCarrierWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull carrier enriches for the nightly close. */
export function isHullCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull carrier enriches so finance can reconcile. */
export function isHullCarrierWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

