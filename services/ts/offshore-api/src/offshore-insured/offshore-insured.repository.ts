// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-insured - for the claims handler queue

import { Pool } from 'pg';
import { OffshoreInsured } from './offshore-insured.model';

export class OffshoreInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<OffshoreInsured[]> {
    const { rows } = await this.pool.query<OffshoreInsured>(
      'SELECT insured_no AS "insuredNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", container_count AS "containerCount" FROM qnm.offshore_insured WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreInsured[]> {
    const { rows } = await this.pool.query<OffshoreInsured>(
      'SELECT insured_no AS "insuredNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", container_count AS "containerCount" FROM qnm.offshore_insured WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<OffshoreInsured[]> {
    const { rows } = await this.pool.query<OffshoreInsured>(
      'SELECT insured_no AS "insuredNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", container_count AS "containerCount" FROM qnm.offshore_insured WHERE quantity = $1 ORDER BY offshore_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Offshore insured loads when the surveyor report arrives. */
export function isOffshoreInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore insured enriches so finance can reconcile. */
export function isOffshoreInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

