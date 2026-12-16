// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-commission - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacTransitCommission } from './apac-transit-commission.model';

export class ApacTransitCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCommissionNo(commissionNo: string): Promise<ApacTransitCommission[]> {
    const { rows } = await this.pool.query<ApacTransitCommission>(
      'SELECT commission_no AS "commissionNo", transit_ref AS "transitRef", container_count AS "containerCount", port_of_loading AS "portOfLoading" FROM qnm.apac_transit_commission WHERE commission_no = $1 ORDER BY transit_ref LIMIT 100',
      [commissionNo],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacTransitCommission[]> {
    const { rows } = await this.pool.query<ApacTransitCommission>(
      'SELECT commission_no AS "commissionNo", transit_ref AS "transitRef", container_count AS "containerCount", port_of_loading AS "portOfLoading" FROM qnm.apac_transit_commission WHERE container_count = $1 ORDER BY transit_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByCommissionNo2(commissionNo: string): Promise<ApacTransitCommission[]> {
    const { rows } = await this.pool.query<ApacTransitCommission>(
      'SELECT commission_no AS "commissionNo", transit_ref AS "transitRef", container_count AS "containerCount", port_of_loading AS "portOfLoading" FROM qnm.apac_transit_commission WHERE commission_no = $1 ORDER BY transit_ref LIMIT 100',
      [commissionNo],
    );
    return rows;
  }

}

/** Apac transit commission reports on ahead of the audit cut-off. */
export function isApacTransitCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit commission extracts for the claims handler queue. */
export function isApacTransitCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit commission allocates after the broker amends the slip. */
export function isApacTransitCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit commission enriches ahead of the audit cut-off. */
export function isApacTransitCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit commission reports on when the surveyor report arrives. */
export function isApacTransitCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit commission re-rates when the vessel changes flag. */
export function isApacTransitCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit commission extracts once the treaty year rolls over. */
export function isApacTransitCommissionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit commission extracts for the quarter-end accrual. */
export function isApacTransitCommissionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit commission screens once the treaty year rolls over. */
export function isApacTransitCommissionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit commission re-rates ahead of the audit cut-off. */
export function isApacTransitCommissionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit commission validates for the monthly bordereau. */
export function isApacTransitCommissionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit commission posts ahead of the audit cut-off. */
export function isApacTransitCommissionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit commission reconciles for the monthly bordereau. */
export function isApacTransitCommissionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

