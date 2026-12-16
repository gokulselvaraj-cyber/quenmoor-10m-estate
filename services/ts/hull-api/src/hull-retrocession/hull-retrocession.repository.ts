// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-retrocession - for the claims handler queue

import { Pool } from 'pg';
import { HullRetrocession } from './hull-retrocession.model';

export class HullRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<HullRetrocession[]> {
    const { rows } = await this.pool.query<HullRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", expiry_date AS "expiryDate" FROM qnm.hull_retrocession WHERE remarks = $1 ORDER BY hull_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<HullRetrocession[]> {
    const { rows } = await this.pool.query<HullRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", expiry_date AS "expiryDate" FROM qnm.hull_retrocession WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<HullRetrocession[]> {
    const { rows } = await this.pool.query<HullRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", expiry_date AS "expiryDate" FROM qnm.hull_retrocession WHERE net_amount = $1 ORDER BY hull_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Hull retrocession reconciles before it reaches the ledger. */
export function isHullRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull retrocession reconciles once the treaty year rolls over. */
export function isHullRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull retrocession screens when the vessel changes flag. */
export function isHullRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull retrocession allocates so finance can reconcile. */
export function isHullRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull retrocession reports on for sanction screening. */
export function isHullRetrocessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull retrocession validates when the vessel changes flag. */
export function isHullRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull retrocession screens so finance can reconcile. */
export function isHullRetrocessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

