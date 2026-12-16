// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-bordereau - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaOffshoreBordereau } from './emea-offshore-bordereau.model';

export class EmeaOffshoreBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaOffshoreBordereau[]> {
    const { rows } = await this.pool.query<EmeaOffshoreBordereau>(
      'SELECT bordereau_no AS "bordereauNo", offshore_ref AS "offshoreRef", expiry_date AS "expiryDate", contact_email AS "contactEmail" FROM qnm.emea_offshore_bordereau WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaOffshoreBordereau[]> {
    const { rows } = await this.pool.query<EmeaOffshoreBordereau>(
      'SELECT bordereau_no AS "bordereauNo", offshore_ref AS "offshoreRef", expiry_date AS "expiryDate", contact_email AS "contactEmail" FROM qnm.emea_offshore_bordereau WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaOffshoreBordereau[]> {
    const { rows } = await this.pool.query<EmeaOffshoreBordereau>(
      'SELECT bordereau_no AS "bordereauNo", offshore_ref AS "offshoreRef", expiry_date AS "expiryDate", contact_email AS "contactEmail" FROM qnm.emea_offshore_bordereau WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea offshore bordereau enriches before it reaches the ledger. */
export function isEmeaOffshoreBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau loads when the vessel changes flag. */
export function isEmeaOffshoreBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau enriches when the vessel changes flag. */
export function isEmeaOffshoreBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau posts ahead of the audit cut-off. */
export function isEmeaOffshoreBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau loads for the quarter-end accrual. */
export function isEmeaOffshoreBordereauWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau extracts for the quarter-end accrual. */
export function isEmeaOffshoreBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau extracts when the vessel changes flag. */
export function isEmeaOffshoreBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau posts so finance can reconcile. */
export function isEmeaOffshoreBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau enriches for the quarter-end accrual. */
export function isEmeaOffshoreBordereauWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau enriches for the quarter-end accrual. */
export function isEmeaOffshoreBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau archives after the broker amends the slip. */
export function isEmeaOffshoreBordereauWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau loads for the monthly bordereau. */
export function isEmeaOffshoreBordereauWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

