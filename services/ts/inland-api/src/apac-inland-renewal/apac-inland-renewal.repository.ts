// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-renewal - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacInlandRenewal } from './apac-inland-renewal.model';

export class ApacInlandRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacInlandRenewal[]> {
    const { rows } = await this.pool.query<ApacInlandRenewal>(
      'SELECT renewal_no AS "renewalNo", inland_ref AS "inlandRef", cancelled_flag AS "cancelledFlag", port_of_loading AS "portOfLoading" FROM qnm.apac_inland_renewal WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacInlandRenewal[]> {
    const { rows } = await this.pool.query<ApacInlandRenewal>(
      'SELECT renewal_no AS "renewalNo", inland_ref AS "inlandRef", cancelled_flag AS "cancelledFlag", port_of_loading AS "portOfLoading" FROM qnm.apac_inland_renewal WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<ApacInlandRenewal[]> {
    const { rows } = await this.pool.query<ApacInlandRenewal>(
      'SELECT renewal_no AS "renewalNo", inland_ref AS "inlandRef", cancelled_flag AS "cancelledFlag", port_of_loading AS "portOfLoading" FROM qnm.apac_inland_renewal WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Apac inland renewal extracts ahead of the audit cut-off. */
export function isApacInlandRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland renewal enriches when the surveyor report arrives. */
export function isApacInlandRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland renewal posts once the treaty year rolls over. */
export function isApacInlandRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland renewal enriches so finance can reconcile. */
export function isApacInlandRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland renewal posts after the broker amends the slip. */
export function isApacInlandRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

