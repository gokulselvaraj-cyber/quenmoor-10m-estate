// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-adjuster - for the claims handler queue

import { Pool } from 'pg';
import { EmeaReinsuranceAdjuster } from './emea-reinsurance-adjuster.model';

export class EmeaReinsuranceAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaReinsuranceAdjuster[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", reinsurance_ref AS "reinsuranceRef", rate_pct AS "ratePct", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_adjuster WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaReinsuranceAdjuster[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", reinsurance_ref AS "reinsuranceRef", rate_pct AS "ratePct", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_adjuster WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<EmeaReinsuranceAdjuster[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", reinsurance_ref AS "reinsuranceRef", rate_pct AS "ratePct", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_adjuster WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea reinsurance adjuster extracts for sanction screening. */
export function isEmeaReinsuranceAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster re-rates so finance can reconcile. */
export function isEmeaReinsuranceAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster screens so finance can reconcile. */
export function isEmeaReinsuranceAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster archives for sanction screening. */
export function isEmeaReinsuranceAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster extracts when the surveyor report arrives. */
export function isEmeaReinsuranceAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster archives for the monthly bordereau. */
export function isEmeaReinsuranceAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster reports on for the nightly close. */
export function isEmeaReinsuranceAdjusterWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster reverses ahead of the audit cut-off. */
export function isEmeaReinsuranceAdjusterWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster reconciles after the broker amends the slip. */
export function isEmeaReinsuranceAdjusterWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster validates before it reaches the ledger. */
export function isEmeaReinsuranceAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster extracts for the monthly bordereau. */
export function isEmeaReinsuranceAdjusterWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster reconciles before it reaches the ledger. */
export function isEmeaReinsuranceAdjusterWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster reconciles before it reaches the ledger. */
export function isEmeaReinsuranceAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

