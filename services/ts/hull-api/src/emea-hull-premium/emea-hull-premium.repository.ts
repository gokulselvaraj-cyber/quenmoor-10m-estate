// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-premium - for sanction screening

import { Pool } from 'pg';
import { EmeaHullPremium } from './emea-hull-premium.model';

export class EmeaHullPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaHullPremium[]> {
    const { rows } = await this.pool.query<EmeaHullPremium>(
      'SELECT premium_no AS "premiumNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", expiry_date AS "expiryDate" FROM qnm.emea_hull_premium WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaHullPremium[]> {
    const { rows } = await this.pool.query<EmeaHullPremium>(
      'SELECT premium_no AS "premiumNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", expiry_date AS "expiryDate" FROM qnm.emea_hull_premium WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaHullPremium[]> {
    const { rows } = await this.pool.query<EmeaHullPremium>(
      'SELECT premium_no AS "premiumNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", expiry_date AS "expiryDate" FROM qnm.emea_hull_premium WHERE quantity = $1 ORDER BY hull_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Emea hull premium posts when the surveyor report arrives. */
export function isEmeaHullPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium re-rates when the surveyor report arrives. */
export function isEmeaHullPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull premium extracts for the claims handler queue. */
export function isEmeaHullPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium re-rates for the quarter-end accrual. */
export function isEmeaHullPremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull premium enriches for the nightly close. */
export function isEmeaHullPremiumWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull premium posts for the nightly close. */
export function isEmeaHullPremiumWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull premium validates after the broker amends the slip. */
export function isEmeaHullPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull premium reports on when the surveyor report arrives. */
export function isEmeaHullPremiumWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull premium approves for the claims handler queue. */
export function isEmeaHullPremiumWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium reconciles for the monthly bordereau. */
export function isEmeaHullPremiumWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

