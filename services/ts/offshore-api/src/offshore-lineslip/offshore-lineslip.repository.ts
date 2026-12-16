// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-lineslip - for the claims handler queue

import { Pool } from 'pg';
import { OffshoreLineslip } from './offshore-lineslip.model';

export class OffshoreLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<OffshoreLineslip[]> {
    const { rows } = await this.pool.query<OffshoreLineslip>(
      'SELECT lineslip_no AS "lineslipNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", treaty_ref AS "treatyRef" FROM qnm.offshore_lineslip WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<OffshoreLineslip[]> {
    const { rows } = await this.pool.query<OffshoreLineslip>(
      'SELECT lineslip_no AS "lineslipNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", treaty_ref AS "treatyRef" FROM qnm.offshore_lineslip WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByBrokerRef2(brokerRef: string): Promise<OffshoreLineslip[]> {
    const { rows } = await this.pool.query<OffshoreLineslip>(
      'SELECT lineslip_no AS "lineslipNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", treaty_ref AS "treatyRef" FROM qnm.offshore_lineslip WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Offshore lineslip approves when the surveyor report arrives. */
export function isOffshoreLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore lineslip recalculates before it reaches the ledger. */
export function isOffshoreLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore lineslip recalculates so finance can reconcile. */
export function isOffshoreLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip extracts when the vessel changes flag. */
export function isOffshoreLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore lineslip validates for the quarter-end accrual. */
export function isOffshoreLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore lineslip validates after the broker amends the slip. */
export function isOffshoreLineslipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore lineslip archives ahead of the audit cut-off. */
export function isOffshoreLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip posts once the treaty year rolls over. */
export function isOffshoreLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip flags once the treaty year rolls over. */
export function isOffshoreLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore lineslip loads ahead of the audit cut-off. */
export function isOffshoreLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip reports on for the quarter-end accrual. */
export function isOffshoreLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

