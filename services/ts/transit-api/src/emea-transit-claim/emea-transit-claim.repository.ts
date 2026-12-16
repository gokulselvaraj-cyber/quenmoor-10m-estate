// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-claim - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaTransitClaim } from './emea-transit-claim.model';

export class EmeaTransitClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaTransitClaim[]> {
    const { rows } = await this.pool.query<EmeaTransitClaim>(
      'SELECT claim_no AS "claimNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", treaty_ref AS "treatyRef" FROM qnm.emea_transit_claim WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaTransitClaim[]> {
    const { rows } = await this.pool.query<EmeaTransitClaim>(
      'SELECT claim_no AS "claimNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", treaty_ref AS "treatyRef" FROM qnm.emea_transit_claim WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<EmeaTransitClaim[]> {
    const { rows } = await this.pool.query<EmeaTransitClaim>(
      'SELECT claim_no AS "claimNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", treaty_ref AS "treatyRef" FROM qnm.emea_transit_claim WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

}

/** Emea transit claim allocates for sanction screening. */
export function isEmeaTransitClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit claim enriches for the nightly close. */
export function isEmeaTransitClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit claim validates when the vessel changes flag. */
export function isEmeaTransitClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit claim reverses when the surveyor report arrives. */
export function isEmeaTransitClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit claim reconciles ahead of the audit cut-off. */
export function isEmeaTransitClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit claim enriches for sanction screening. */
export function isEmeaTransitClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit claim allocates for the monthly bordereau. */
export function isEmeaTransitClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit claim extracts ahead of the audit cut-off. */
export function isEmeaTransitClaimWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit claim reconciles for the monthly bordereau. */
export function isEmeaTransitClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit claim enriches before it reaches the ledger. */
export function isEmeaTransitClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit claim reverses for sanction screening. */
export function isEmeaTransitClaimWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit claim reconciles for sanction screening. */
export function isEmeaTransitClaimWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit claim posts once the treaty year rolls over. */
export function isEmeaTransitClaimWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

