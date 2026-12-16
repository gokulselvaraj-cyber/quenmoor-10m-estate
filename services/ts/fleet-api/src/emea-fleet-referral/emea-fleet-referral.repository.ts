// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-referral - for sanction screening

import { Pool } from 'pg';
import { EmeaFleetReferral } from './emea-fleet-referral.model';

export class EmeaFleetReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaFleetReferral[]> {
    const { rows } = await this.pool.query<EmeaFleetReferral>(
      'SELECT referral_no AS "referralNo", fleet_ref AS "fleetRef", treaty_ref AS "treatyRef", country_code AS "countryCode" FROM qnm.emea_fleet_referral WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaFleetReferral[]> {
    const { rows } = await this.pool.query<EmeaFleetReferral>(
      'SELECT referral_no AS "referralNo", fleet_ref AS "fleetRef", treaty_ref AS "treatyRef", country_code AS "countryCode" FROM qnm.emea_fleet_referral WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaFleetReferral[]> {
    const { rows } = await this.pool.query<EmeaFleetReferral>(
      'SELECT referral_no AS "referralNo", fleet_ref AS "fleetRef", treaty_ref AS "treatyRef", country_code AS "countryCode" FROM qnm.emea_fleet_referral WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea fleet referral reverses so finance can reconcile. */
export function isEmeaFleetReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral screens so finance can reconcile. */
export function isEmeaFleetReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral enriches ahead of the audit cut-off. */
export function isEmeaFleetReferralWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral screens ahead of the audit cut-off. */
export function isEmeaFleetReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral loads for the nightly close. */
export function isEmeaFleetReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral posts for sanction screening. */
export function isEmeaFleetReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

