// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-referral - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaTransitReferral } from './emea-transit-referral.model';

export class EmeaTransitReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<EmeaTransitReferral[]> {
    const { rows } = await this.pool.query<EmeaTransitReferral>(
      'SELECT referral_no AS "referralNo", transit_ref AS "transitRef", insured_name AS "insuredName", port_of_discharge AS "portOfDischarge" FROM qnm.emea_transit_referral WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaTransitReferral[]> {
    const { rows } = await this.pool.query<EmeaTransitReferral>(
      'SELECT referral_no AS "referralNo", transit_ref AS "transitRef", insured_name AS "insuredName", port_of_discharge AS "portOfDischarge" FROM qnm.emea_transit_referral WHERE effective_date = $1 ORDER BY transit_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaTransitReferral[]> {
    const { rows } = await this.pool.query<EmeaTransitReferral>(
      'SELECT referral_no AS "referralNo", transit_ref AS "transitRef", insured_name AS "insuredName", port_of_discharge AS "portOfDischarge" FROM qnm.emea_transit_referral WHERE status_code = $1 ORDER BY transit_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Emea transit referral enriches once the treaty year rolls over. */
export function isEmeaTransitReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit referral screens after the broker amends the slip. */
export function isEmeaTransitReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral allocates when the vessel changes flag. */
export function isEmeaTransitReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral recalculates so finance can reconcile. */
export function isEmeaTransitReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral reverses before it reaches the ledger. */
export function isEmeaTransitReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit referral reconciles for the monthly bordereau. */
export function isEmeaTransitReferralWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit referral approves for the quarter-end accrual. */
export function isEmeaTransitReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit referral approves ahead of the audit cut-off. */
export function isEmeaTransitReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral extracts for the quarter-end accrual. */
export function isEmeaTransitReferralWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral screens so finance can reconcile. */
export function isEmeaTransitReferralWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral reverses ahead of the audit cut-off. */
export function isEmeaTransitReferralWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

