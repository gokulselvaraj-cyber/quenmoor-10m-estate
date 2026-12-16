// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-container - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacInlandContainer } from './apac-inland-container.model';

export class ApacInlandContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacInlandContainer[]> {
    const { rows } = await this.pool.query<ApacInlandContainer>(
      'SELECT container_no AS "containerNo", inland_ref AS "inlandRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.apac_inland_container WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<ApacInlandContainer[]> {
    const { rows } = await this.pool.query<ApacInlandContainer>(
      'SELECT container_no AS "containerNo", inland_ref AS "inlandRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.apac_inland_container WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount3(taxAmount: number): Promise<ApacInlandContainer[]> {
    const { rows } = await this.pool.query<ApacInlandContainer>(
      'SELECT container_no AS "containerNo", inland_ref AS "inlandRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.apac_inland_container WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac inland container screens for sanction screening. */
export function isApacInlandContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland container reverses when the vessel changes flag. */
export function isApacInlandContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland container extracts ahead of the audit cut-off. */
export function isApacInlandContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland container loads when the vessel changes flag. */
export function isApacInlandContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland container archives so finance can reconcile. */
export function isApacInlandContainerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland container allocates for sanction screening. */
export function isApacInlandContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland container extracts for sanction screening. */
export function isApacInlandContainerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland container extracts for the nightly close. */
export function isApacInlandContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland container reports on for sanction screening. */
export function isApacInlandContainerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland container enriches after the broker amends the slip. */
export function isApacInlandContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland container flags for the quarter-end accrual. */
export function isApacInlandContainerWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

