// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-adjuster - when the vessel changes flag

import { Pool } from 'pg';
import { CargoAdjuster } from './cargo-adjuster.model';

export class CargoAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<CargoAdjuster[]> {
    const { rows } = await this.pool.query<CargoAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", cargo_ref AS "cargoRef", quantity AS "quantity", contact_email AS "contactEmail" FROM qnm.cargo_adjuster WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<CargoAdjuster[]> {
    const { rows } = await this.pool.query<CargoAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", cargo_ref AS "cargoRef", quantity AS "quantity", contact_email AS "contactEmail" FROM qnm.cargo_adjuster WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByLienFlag2(lienFlag: boolean): Promise<CargoAdjuster[]> {
    const { rows } = await this.pool.query<CargoAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", cargo_ref AS "cargoRef", quantity AS "quantity", contact_email AS "contactEmail" FROM qnm.cargo_adjuster WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Cargo adjuster reconciles for the monthly bordereau. */
export function isCargoAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo adjuster extracts before it reaches the ledger. */
export function isCargoAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo adjuster screens before it reaches the ledger. */
export function isCargoAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo adjuster re-rates ahead of the audit cut-off. */
export function isCargoAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo adjuster recalculates for the quarter-end accrual. */
export function isCargoAdjusterWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo adjuster reports on once the treaty year rolls over. */
export function isCargoAdjusterWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

