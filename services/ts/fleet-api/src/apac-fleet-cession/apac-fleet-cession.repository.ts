// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-cession - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacFleetCession } from './apac-fleet-cession.model';

export class ApacFleetCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<ApacFleetCession[]> {
    const { rows } = await this.pool.query<ApacFleetCession>(
      'SELECT cession_no AS "cessionNo", fleet_ref AS "fleetRef", expiry_date AS "expiryDate", port_of_loading AS "portOfLoading" FROM qnm.apac_fleet_cession WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacFleetCession[]> {
    const { rows } = await this.pool.query<ApacFleetCession>(
      'SELECT cession_no AS "cessionNo", fleet_ref AS "fleetRef", expiry_date AS "expiryDate", port_of_loading AS "portOfLoading" FROM qnm.apac_fleet_cession WHERE created_by = $1 ORDER BY fleet_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCessionNo(cessionNo: string): Promise<ApacFleetCession[]> {
    const { rows } = await this.pool.query<ApacFleetCession>(
      'SELECT cession_no AS "cessionNo", fleet_ref AS "fleetRef", expiry_date AS "expiryDate", port_of_loading AS "portOfLoading" FROM qnm.apac_fleet_cession WHERE cession_no = $1 ORDER BY fleet_ref LIMIT 500',
      [cessionNo],
    );
    return rows;
  }

}

/** Apac fleet cession allocates when the surveyor report arrives. */
export function isApacFleetCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cession validates once the treaty year rolls over. */
export function isApacFleetCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cession reverses for the claims handler queue. */
export function isApacFleetCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet cession screens ahead of the audit cut-off. */
export function isApacFleetCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet cession reconciles for sanction screening. */
export function isApacFleetCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

