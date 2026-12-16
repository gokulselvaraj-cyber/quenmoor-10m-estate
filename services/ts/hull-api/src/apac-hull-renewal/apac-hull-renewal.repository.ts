// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-renewal - before it reaches the ledger

import { Pool } from 'pg';
import { ApacHullRenewal } from './apac-hull-renewal.model';

export class ApacHullRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ApacHullRenewal[]> {
    const { rows } = await this.pool.query<ApacHullRenewal>(
      'SELECT renewal_no AS "renewalNo", hull_ref AS "hullRef", net_amount AS "netAmount", country_code AS "countryCode" FROM qnm.apac_hull_renewal WHERE created_by = $1 ORDER BY hull_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByRenewalNo(renewalNo: string): Promise<ApacHullRenewal[]> {
    const { rows } = await this.pool.query<ApacHullRenewal>(
      'SELECT renewal_no AS "renewalNo", hull_ref AS "hullRef", net_amount AS "netAmount", country_code AS "countryCode" FROM qnm.apac_hull_renewal WHERE renewal_no = $1 ORDER BY hull_ref LIMIT 100',
      [renewalNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacHullRenewal[]> {
    const { rows } = await this.pool.query<ApacHullRenewal>(
      'SELECT renewal_no AS "renewalNo", hull_ref AS "hullRef", net_amount AS "netAmount", country_code AS "countryCode" FROM qnm.apac_hull_renewal WHERE net_amount = $1 ORDER BY hull_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Apac hull renewal approves for sanction screening. */
export function isApacHullRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull renewal reverses ahead of the audit cut-off. */
export function isApacHullRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull renewal reverses so finance can reconcile. */
export function isApacHullRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull renewal screens once the treaty year rolls over. */
export function isApacHullRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull renewal flags so finance can reconcile. */
export function isApacHullRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull renewal flags for the nightly close. */
export function isApacHullRenewalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull renewal enriches for the nightly close. */
export function isApacHullRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull renewal screens for sanction screening. */
export function isApacHullRenewalWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

