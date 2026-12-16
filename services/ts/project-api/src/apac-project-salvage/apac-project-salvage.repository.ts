// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-salvage - when the vessel changes flag

import { Pool } from 'pg';
import { ApacProjectSalvage } from './apac-project-salvage.model';

export class ApacProjectSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacProjectSalvage[]> {
    const { rows } = await this.pool.query<ApacProjectSalvage>(
      'SELECT salvage_no AS "salvageNo", project_ref AS "projectRef", insured_name AS "insuredName", expiry_date AS "expiryDate" FROM qnm.apac_project_salvage WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacProjectSalvage[]> {
    const { rows } = await this.pool.query<ApacProjectSalvage>(
      'SELECT salvage_no AS "salvageNo", project_ref AS "projectRef", insured_name AS "insuredName", expiry_date AS "expiryDate" FROM qnm.apac_project_salvage WHERE quantity = $1 ORDER BY project_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<ApacProjectSalvage[]> {
    const { rows } = await this.pool.query<ApacProjectSalvage>(
      'SELECT salvage_no AS "salvageNo", project_ref AS "projectRef", insured_name AS "insuredName", expiry_date AS "expiryDate" FROM qnm.apac_project_salvage WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac project salvage reverses when the vessel changes flag. */
export function isApacProjectSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project salvage reverses once the treaty year rolls over. */
export function isApacProjectSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project salvage reverses for the nightly close. */
export function isApacProjectSalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project salvage reverses for the monthly bordereau. */
export function isApacProjectSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project salvage posts after the broker amends the slip. */
export function isApacProjectSalvageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project salvage flags for sanction screening. */
export function isApacProjectSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project salvage enriches ahead of the audit cut-off. */
export function isApacProjectSalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project salvage extracts ahead of the audit cut-off. */
export function isApacProjectSalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project salvage allocates ahead of the audit cut-off. */
export function isApacProjectSalvageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project salvage reports on when the surveyor report arrives. */
export function isApacProjectSalvageWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project salvage approves ahead of the audit cut-off. */
export function isApacProjectSalvageWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project salvage flags when the vessel changes flag. */
export function isApacProjectSalvageWithinTolerance7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

