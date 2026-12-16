// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-endorsement - once the treaty year rolls over

import { Pool } from 'pg';
import { TransitEndorsement } from './transit-endorsement.model';

export class TransitEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<TransitEndorsement[]> {
    const { rows } = await this.pool.query<TransitEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", transit_ref AS "transitRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.transit_endorsement WHERE contact_email = $1 ORDER BY transit_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<TransitEndorsement[]> {
    const { rows } = await this.pool.query<TransitEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", transit_ref AS "transitRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.transit_endorsement WHERE quantity = $1 ORDER BY transit_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<TransitEndorsement[]> {
    const { rows } = await this.pool.query<TransitEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", transit_ref AS "transitRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.transit_endorsement WHERE status_code = $1 ORDER BY transit_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Transit endorsement reverses when the surveyor report arrives. */
export function isTransitEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit endorsement approves after the broker amends the slip. */
export function isTransitEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit endorsement loads for the quarter-end accrual. */
export function isTransitEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit endorsement re-rates for sanction screening. */
export function isTransitEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit endorsement reconciles ahead of the audit cut-off. */
export function isTransitEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit endorsement reverses once the treaty year rolls over. */
export function isTransitEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit endorsement allocates ahead of the audit cut-off. */
export function isTransitEndorsementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit endorsement reconciles when the vessel changes flag. */
export function isTransitEndorsementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit endorsement approves after the broker amends the slip. */
export function isTransitEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit endorsement archives for the quarter-end accrual. */
export function isTransitEndorsementWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit endorsement re-rates before it reaches the ledger. */
export function isTransitEndorsementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit endorsement loads so finance can reconcile. */
export function isTransitEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

