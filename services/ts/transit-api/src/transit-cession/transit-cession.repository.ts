// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-cession - for the claims handler queue

import { Pool } from 'pg';
import { TransitCession } from './transit-cession.model';

export class TransitCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<TransitCession[]> {
    const { rows } = await this.pool.query<TransitCession>(
      'SELECT cession_no AS "cessionNo", transit_ref AS "transitRef", cargo_class AS "cargoClass", lien_flag AS "lienFlag" FROM qnm.transit_cession WHERE net_amount = $1 ORDER BY transit_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<TransitCession[]> {
    const { rows } = await this.pool.query<TransitCession>(
      'SELECT cession_no AS "cessionNo", transit_ref AS "transitRef", cargo_class AS "cargoClass", lien_flag AS "lienFlag" FROM qnm.transit_cession WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<TransitCession[]> {
    const { rows } = await this.pool.query<TransitCession>(
      'SELECT cession_no AS "cessionNo", transit_ref AS "transitRef", cargo_class AS "cargoClass", lien_flag AS "lienFlag" FROM qnm.transit_cession WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

}

/** Transit cession archives once the treaty year rolls over. */
export function isTransitCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cession reports on for the nightly close. */
export function isTransitCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit cession reconciles for the quarter-end accrual. */
export function isTransitCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cession reverses after the broker amends the slip. */
export function isTransitCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cession extracts for the claims handler queue. */
export function isTransitCessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit cession reconciles for sanction screening. */
export function isTransitCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cession screens for the quarter-end accrual. */
export function isTransitCessionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit cession recalculates when the surveyor report arrives. */
export function isTransitCessionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit cession loads when the vessel changes flag. */
export function isTransitCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

