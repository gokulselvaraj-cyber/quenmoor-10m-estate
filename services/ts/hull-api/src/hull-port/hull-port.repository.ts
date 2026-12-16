// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-port - so finance can reconcile

import { Pool } from 'pg';
import { HullPort } from './hull-port.model';

export class HullPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<HullPort[]> {
    const { rows } = await this.pool.query<HullPort>(
      'SELECT port_no AS "portNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", currency_code AS "currencyCode" FROM qnm.hull_port WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<HullPort[]> {
    const { rows } = await this.pool.query<HullPort>(
      'SELECT port_no AS "portNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", currency_code AS "currencyCode" FROM qnm.hull_port WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<HullPort[]> {
    const { rows } = await this.pool.query<HullPort>(
      'SELECT port_no AS "portNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", currency_code AS "currencyCode" FROM qnm.hull_port WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Hull port enriches for the quarter-end accrual. */
export function isHullPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull port allocates for the quarter-end accrual. */
export function isHullPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull port reports on when the surveyor report arrives. */
export function isHullPortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull port flags so finance can reconcile. */
export function isHullPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull port re-rates before it reaches the ledger. */
export function isHullPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull port enriches for sanction screening. */
export function isHullPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull port reconciles for the quarter-end accrual. */
export function isHullPortWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull port screens before it reaches the ledger. */
export function isHullPortWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

