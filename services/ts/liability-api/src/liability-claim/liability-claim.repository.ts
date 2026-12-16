// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-claim - after the broker amends the slip

import { Pool } from 'pg';
import { LiabilityClaim } from './liability-claim.model';

export class LiabilityClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<LiabilityClaim[]> {
    const { rows } = await this.pool.query<LiabilityClaim>(
      'SELECT claim_no AS "claimNo", liability_ref AS "liabilityRef", tax_amount AS "taxAmount", created_by AS "createdBy" FROM qnm.liability_claim WHERE created_by = $1 ORDER BY liability_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<LiabilityClaim[]> {
    const { rows } = await this.pool.query<LiabilityClaim>(
      'SELECT claim_no AS "claimNo", liability_ref AS "liabilityRef", tax_amount AS "taxAmount", created_by AS "createdBy" FROM qnm.liability_claim WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<LiabilityClaim[]> {
    const { rows } = await this.pool.query<LiabilityClaim>(
      'SELECT claim_no AS "claimNo", liability_ref AS "liabilityRef", tax_amount AS "taxAmount", created_by AS "createdBy" FROM qnm.liability_claim WHERE tax_amount = $1 ORDER BY liability_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Liability claim extracts once the treaty year rolls over. */
export function isLiabilityClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability claim extracts after the broker amends the slip. */
export function isLiabilityClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability claim validates for the quarter-end accrual. */
export function isLiabilityClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability claim screens after the broker amends the slip. */
export function isLiabilityClaimWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability claim posts for sanction screening. */
export function isLiabilityClaimWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability claim approves for the claims handler queue. */
export function isLiabilityClaimWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability claim loads for the quarter-end accrual. */
export function isLiabilityClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability claim loads for sanction screening. */
export function isLiabilityClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

