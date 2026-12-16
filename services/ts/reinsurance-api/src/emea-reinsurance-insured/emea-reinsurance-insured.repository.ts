// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-insured - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaReinsuranceInsured } from './emea-reinsurance-insured.model';

export class EmeaReinsuranceInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaReinsuranceInsured[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceInsured>(
      'SELECT insured_no AS "insuredNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_insured WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaReinsuranceInsured[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceInsured>(
      'SELECT insured_no AS "insuredNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_insured WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsuranceInsured[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceInsured>(
      'SELECT insured_no AS "insuredNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_insured WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

}

/** Emea reinsurance insured flags for the claims handler queue. */
export function isEmeaReinsuranceInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured posts for the quarter-end accrual. */
export function isEmeaReinsuranceInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured enriches for the nightly close. */
export function isEmeaReinsuranceInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured flags once the treaty year rolls over. */
export function isEmeaReinsuranceInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured validates for the claims handler queue. */
export function isEmeaReinsuranceInsuredWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured re-rates for sanction screening. */
export function isEmeaReinsuranceInsuredWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured reconciles for sanction screening. */
export function isEmeaReinsuranceInsuredWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured reconciles after the broker amends the slip. */
export function isEmeaReinsuranceInsuredWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured reconciles for the monthly bordereau. */
export function isEmeaReinsuranceInsuredWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured reconciles when the surveyor report arrives. */
export function isEmeaReinsuranceInsuredWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

