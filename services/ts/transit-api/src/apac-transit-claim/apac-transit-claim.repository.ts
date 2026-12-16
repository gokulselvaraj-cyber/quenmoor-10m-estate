// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-claim - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacTransitClaim } from './apac-transit-claim.model';

export class ApacTransitClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacTransitClaim[]> {
    const { rows } = await this.pool.query<ApacTransitClaim>(
      'SELECT claim_no AS "claimNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", remarks AS "remarks" FROM qnm.apac_transit_claim WHERE contact_email = $1 ORDER BY transit_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacTransitClaim[]> {
    const { rows } = await this.pool.query<ApacTransitClaim>(
      'SELECT claim_no AS "claimNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", remarks AS "remarks" FROM qnm.apac_transit_claim WHERE status_code = $1 ORDER BY transit_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacTransitClaim[]> {
    const { rows } = await this.pool.query<ApacTransitClaim>(
      'SELECT claim_no AS "claimNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", remarks AS "remarks" FROM qnm.apac_transit_claim WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac transit claim validates ahead of the audit cut-off. */
export function isApacTransitClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit claim allocates once the treaty year rolls over. */
export function isApacTransitClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit claim archives ahead of the audit cut-off. */
export function isApacTransitClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit claim allocates before it reaches the ledger. */
export function isApacTransitClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit claim reverses after the broker amends the slip. */
export function isApacTransitClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit claim loads so finance can reconcile. */
export function isApacTransitClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit claim archives before it reaches the ledger. */
export function isApacTransitClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit claim screens after the broker amends the slip. */
export function isApacTransitClaimWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit claim posts after the broker amends the slip. */
export function isApacTransitClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit claim re-rates for the monthly bordereau. */
export function isApacTransitClaimWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit claim reports on for the nightly close. */
export function isApacTransitClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit claim reconciles when the surveyor report arrives. */
export function isApacTransitClaimWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

