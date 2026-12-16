// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-depot - for sanction screening

import { Pool } from 'pg';
import { ApacInlandDepot } from './apac-inland-depot.model';

export class ApacInlandDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacInlandDepot[]> {
    const { rows } = await this.pool.query<ApacInlandDepot>(
      'SELECT depot_no AS "depotNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", gross_amount AS "grossAmount" FROM qnm.apac_inland_depot WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacInlandDepot[]> {
    const { rows } = await this.pool.query<ApacInlandDepot>(
      'SELECT depot_no AS "depotNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", gross_amount AS "grossAmount" FROM qnm.apac_inland_depot WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacInlandDepot[]> {
    const { rows } = await this.pool.query<ApacInlandDepot>(
      'SELECT depot_no AS "depotNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", gross_amount AS "grossAmount" FROM qnm.apac_inland_depot WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac inland depot reverses so finance can reconcile. */
export function isApacInlandDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland depot re-rates for the monthly bordereau. */
export function isApacInlandDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot allocates before it reaches the ledger. */
export function isApacInlandDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot approves so finance can reconcile. */
export function isApacInlandDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot posts after the broker amends the slip. */
export function isApacInlandDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland depot loads once the treaty year rolls over. */
export function isApacInlandDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland depot allocates for the monthly bordereau. */
export function isApacInlandDepotWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland depot reconciles for sanction screening. */
export function isApacInlandDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland depot enriches for the quarter-end accrual. */
export function isApacInlandDepotWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland depot enriches for the nightly close. */
export function isApacInlandDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland depot enriches ahead of the audit cut-off. */
export function isApacInlandDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot extracts for the monthly bordereau. */
export function isApacInlandDepotWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot approves once the treaty year rolls over. */
export function isApacInlandDepotWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

