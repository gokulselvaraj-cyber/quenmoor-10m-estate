// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-premium - when the surveyor report arrives

import { Pool } from 'pg';
import { LiabilityPremium } from './liability-premium.model';

export class LiabilityPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<LiabilityPremium[]> {
    const { rows } = await this.pool.query<LiabilityPremium>(
      'SELECT premium_no AS "premiumNo", liability_ref AS "liabilityRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.liability_premium WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<LiabilityPremium[]> {
    const { rows } = await this.pool.query<LiabilityPremium>(
      'SELECT premium_no AS "premiumNo", liability_ref AS "liabilityRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.liability_premium WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityPremium[]> {
    const { rows } = await this.pool.query<LiabilityPremium>(
      'SELECT premium_no AS "premiumNo", liability_ref AS "liabilityRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.liability_premium WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

}

/** Liability premium loads when the surveyor report arrives. */
export function isLiabilityPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability premium flags for the monthly bordereau. */
export function isLiabilityPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability premium allocates when the vessel changes flag. */
export function isLiabilityPremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability premium reconciles so finance can reconcile. */
export function isLiabilityPremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability premium reports on for the quarter-end accrual. */
export function isLiabilityPremiumWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability premium enriches before it reaches the ledger. */
export function isLiabilityPremiumWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability premium posts for sanction screening. */
export function isLiabilityPremiumWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

