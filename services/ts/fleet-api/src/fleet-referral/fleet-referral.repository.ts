// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-referral - for the monthly bordereau

import { Pool } from 'pg';
import { FleetReferral } from './fleet-referral.model';

export class FleetReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<FleetReferral[]> {
    const { rows } = await this.pool.query<FleetReferral>(
      'SELECT referral_no AS "referralNo", fleet_ref AS "fleetRef", country_code AS "countryCode", treaty_ref AS "treatyRef" FROM qnm.fleet_referral WHERE remarks = $1 ORDER BY fleet_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<FleetReferral[]> {
    const { rows } = await this.pool.query<FleetReferral>(
      'SELECT referral_no AS "referralNo", fleet_ref AS "fleetRef", country_code AS "countryCode", treaty_ref AS "treatyRef" FROM qnm.fleet_referral WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<FleetReferral[]> {
    const { rows } = await this.pool.query<FleetReferral>(
      'SELECT referral_no AS "referralNo", fleet_ref AS "fleetRef", country_code AS "countryCode", treaty_ref AS "treatyRef" FROM qnm.fleet_referral WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Fleet referral extracts for the quarter-end accrual. */
export function isFleetReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral loads for the claims handler queue. */
export function isFleetReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet referral reverses when the vessel changes flag. */
export function isFleetReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet referral enriches so finance can reconcile. */
export function isFleetReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral validates for the nightly close. */
export function isFleetReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral recalculates ahead of the audit cut-off. */
export function isFleetReferralWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet referral reports on for sanction screening. */
export function isFleetReferralWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral extracts so finance can reconcile. */
export function isFleetReferralWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral flags for the nightly close. */
export function isFleetReferralWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet referral extracts for sanction screening. */
export function isFleetReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral re-rates for the claims handler queue. */
export function isFleetReferralWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral extracts when the surveyor report arrives. */
export function isFleetReferralWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

