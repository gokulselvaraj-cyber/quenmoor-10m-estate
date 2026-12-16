// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-referral - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaLiabilityReferral } from './emea-liability-referral.model';

export class EmeaLiabilityReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaLiabilityReferral[]> {
    const { rows } = await this.pool.query<EmeaLiabilityReferral>(
      'SELECT referral_no AS "referralNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", reserve_amount AS "reserveAmount" FROM qnm.emea_liability_referral WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaLiabilityReferral[]> {
    const { rows } = await this.pool.query<EmeaLiabilityReferral>(
      'SELECT referral_no AS "referralNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", reserve_amount AS "reserveAmount" FROM qnm.emea_liability_referral WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaLiabilityReferral[]> {
    const { rows } = await this.pool.query<EmeaLiabilityReferral>(
      'SELECT referral_no AS "referralNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", reserve_amount AS "reserveAmount" FROM qnm.emea_liability_referral WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea liability referral archives before it reaches the ledger. */
export function isEmeaLiabilityReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral archives for the monthly bordereau. */
export function isEmeaLiabilityReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability referral reconciles ahead of the audit cut-off. */
export function isEmeaLiabilityReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral screens before it reaches the ledger. */
export function isEmeaLiabilityReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability referral re-rates for the nightly close. */
export function isEmeaLiabilityReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability referral enriches after the broker amends the slip. */
export function isEmeaLiabilityReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral reports on for the nightly close. */
export function isEmeaLiabilityReferralWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral archives when the vessel changes flag. */
export function isEmeaLiabilityReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability referral reports on when the surveyor report arrives. */
export function isEmeaLiabilityReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

