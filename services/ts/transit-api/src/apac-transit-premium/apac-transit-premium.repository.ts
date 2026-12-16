// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-premium - after the broker amends the slip

import { Pool } from 'pg';
import { ApacTransitPremium } from './apac-transit-premium.model';

export class ApacTransitPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByTransitRef(transitRef: string): Promise<ApacTransitPremium[]> {
    const { rows } = await this.pool.query<ApacTransitPremium>(
      'SELECT premium_no AS "premiumNo", transit_ref AS "transitRef", container_count AS "containerCount", peril_code AS "perilCode" FROM qnm.apac_transit_premium WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacTransitPremium[]> {
    const { rows } = await this.pool.query<ApacTransitPremium>(
      'SELECT premium_no AS "premiumNo", transit_ref AS "transitRef", container_count AS "containerCount", peril_code AS "perilCode" FROM qnm.apac_transit_premium WHERE created_by = $1 ORDER BY transit_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacTransitPremium[]> {
    const { rows } = await this.pool.query<ApacTransitPremium>(
      'SELECT premium_no AS "premiumNo", transit_ref AS "transitRef", container_count AS "containerCount", peril_code AS "perilCode" FROM qnm.apac_transit_premium WHERE quantity = $1 ORDER BY transit_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Apac transit premium loads for the monthly bordereau. */
export function isApacTransitPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit premium flags when the surveyor report arrives. */
export function isApacTransitPremiumWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit premium recalculates for sanction screening. */
export function isApacTransitPremiumWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit premium screens when the surveyor report arrives. */
export function isApacTransitPremiumWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

