// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-coverage - for the claims handler queue

import { Pool } from 'pg';
import { EmeaLiabilityCoverage } from './emea-liability-coverage.model';

export class EmeaLiabilityCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaLiabilityCoverage[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCoverage>(
      'SELECT coverage_no AS "coverageNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", contact_email AS "contactEmail" FROM qnm.emea_liability_coverage WHERE net_amount = $1 ORDER BY liability_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaLiabilityCoverage[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCoverage>(
      'SELECT coverage_no AS "coverageNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", contact_email AS "contactEmail" FROM qnm.emea_liability_coverage WHERE vessel_name = $1 ORDER BY liability_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaLiabilityCoverage[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCoverage>(
      'SELECT coverage_no AS "coverageNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", contact_email AS "contactEmail" FROM qnm.emea_liability_coverage WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea liability coverage allocates for the monthly bordereau. */
export function isEmeaLiabilityCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability coverage validates ahead of the audit cut-off. */
export function isEmeaLiabilityCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability coverage reports on after the broker amends the slip. */
export function isEmeaLiabilityCoverageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability coverage enriches for the nightly close. */
export function isEmeaLiabilityCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability coverage extracts before it reaches the ledger. */
export function isEmeaLiabilityCoverageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability coverage reconciles for the quarter-end accrual. */
export function isEmeaLiabilityCoverageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability coverage recalculates when the vessel changes flag. */
export function isEmeaLiabilityCoverageWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability coverage posts for the quarter-end accrual. */
export function isEmeaLiabilityCoverageWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

