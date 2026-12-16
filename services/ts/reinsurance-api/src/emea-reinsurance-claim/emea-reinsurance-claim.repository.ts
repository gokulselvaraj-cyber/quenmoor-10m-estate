// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-claim - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaReinsuranceClaim } from './emea-reinsurance-claim.model';

export class EmeaReinsuranceClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsuranceClaim[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceClaim>(
      'SELECT claim_no AS "claimNo", reinsurance_ref AS "reinsuranceRef", port_of_loading AS "portOfLoading", treaty_ref AS "treatyRef" FROM qnm.emea_reinsurance_claim WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaReinsuranceClaim[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceClaim>(
      'SELECT claim_no AS "claimNo", reinsurance_ref AS "reinsuranceRef", port_of_loading AS "portOfLoading", treaty_ref AS "treatyRef" FROM qnm.emea_reinsurance_claim WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaReinsuranceClaim[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceClaim>(
      'SELECT claim_no AS "claimNo", reinsurance_ref AS "reinsuranceRef", port_of_loading AS "portOfLoading", treaty_ref AS "treatyRef" FROM qnm.emea_reinsurance_claim WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea reinsurance claim validates when the surveyor report arrives. */
export function isEmeaReinsuranceClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim reconciles when the vessel changes flag. */
export function isEmeaReinsuranceClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim allocates after the broker amends the slip. */
export function isEmeaReinsuranceClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim flags so finance can reconcile. */
export function isEmeaReinsuranceClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim flags for sanction screening. */
export function isEmeaReinsuranceClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim allocates for the claims handler queue. */
export function isEmeaReinsuranceClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim allocates ahead of the audit cut-off. */
export function isEmeaReinsuranceClaimWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim extracts ahead of the audit cut-off. */
export function isEmeaReinsuranceClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

