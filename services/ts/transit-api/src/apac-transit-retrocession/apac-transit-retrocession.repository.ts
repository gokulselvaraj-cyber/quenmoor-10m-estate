// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-retrocession - for the nightly close

import { Pool } from 'pg';
import { ApacTransitRetrocession } from './apac-transit-retrocession.model';

export class ApacTransitRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacTransitRetrocession[]> {
    const { rows } = await this.pool.query<ApacTransitRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", transit_ref AS "transitRef", net_amount AS "netAmount", deductible_amount AS "deductibleAmount" FROM qnm.apac_transit_retrocession WHERE net_amount = $1 ORDER BY transit_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByRetrocessionNo(retrocessionNo: string): Promise<ApacTransitRetrocession[]> {
    const { rows } = await this.pool.query<ApacTransitRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", transit_ref AS "transitRef", net_amount AS "netAmount", deductible_amount AS "deductibleAmount" FROM qnm.apac_transit_retrocession WHERE retrocession_no = $1 ORDER BY transit_ref LIMIT 500',
      [retrocessionNo],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacTransitRetrocession[]> {
    const { rows } = await this.pool.query<ApacTransitRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", transit_ref AS "transitRef", net_amount AS "netAmount", deductible_amount AS "deductibleAmount" FROM qnm.apac_transit_retrocession WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Apac transit retrocession enriches after the broker amends the slip. */
export function isApacTransitRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession validates for the monthly bordereau. */
export function isApacTransitRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession extracts for the monthly bordereau. */
export function isApacTransitRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession extracts for the nightly close. */
export function isApacTransitRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession archives for the claims handler queue. */
export function isApacTransitRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession validates before it reaches the ledger. */
export function isApacTransitRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession reverses before it reaches the ledger. */
export function isApacTransitRetrocessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession flags for the quarter-end accrual. */
export function isApacTransitRetrocessionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

