// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-premium - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacProjectPremium } from './apac-project-premium.model';

export class ApacProjectPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<ApacProjectPremium[]> {
    const { rows } = await this.pool.query<ApacProjectPremium>(
      'SELECT premium_no AS "premiumNo", project_ref AS "projectRef", lien_flag AS "lienFlag", broker_ref AS "brokerRef" FROM qnm.apac_project_premium WHERE lien_flag = $1 ORDER BY project_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacProjectPremium[]> {
    const { rows } = await this.pool.query<ApacProjectPremium>(
      'SELECT premium_no AS "premiumNo", project_ref AS "projectRef", lien_flag AS "lienFlag", broker_ref AS "brokerRef" FROM qnm.apac_project_premium WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacProjectPremium[]> {
    const { rows } = await this.pool.query<ApacProjectPremium>(
      'SELECT premium_no AS "premiumNo", project_ref AS "projectRef", lien_flag AS "lienFlag", broker_ref AS "brokerRef" FROM qnm.apac_project_premium WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Apac project premium extracts once the treaty year rolls over. */
export function isApacProjectPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project premium allocates before it reaches the ledger. */
export function isApacProjectPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project premium reverses so finance can reconcile. */
export function isApacProjectPremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project premium archives for the monthly bordereau. */
export function isApacProjectPremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project premium reconciles when the surveyor report arrives. */
export function isApacProjectPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project premium recalculates once the treaty year rolls over. */
export function isApacProjectPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project premium recalculates for sanction screening. */
export function isApacProjectPremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project premium screens for the nightly close. */
export function isApacProjectPremiumWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project premium enriches before it reaches the ledger. */
export function isApacProjectPremiumWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project premium extracts once the treaty year rolls over. */
export function isApacProjectPremiumWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project premium reconciles for the monthly bordereau. */
export function isApacProjectPremiumWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project premium flags for the nightly close. */
export function isApacProjectPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project premium archives when the vessel changes flag. */
export function isApacProjectPremiumWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

