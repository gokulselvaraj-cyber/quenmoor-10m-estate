// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-bordereau - for the claims handler queue

import { Pool } from 'pg';
import { ApacLiabilityBordereau } from './apac-liability-bordereau.model';

export class ApacLiabilityBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacLiabilityBordereau[]> {
    const { rows } = await this.pool.query<ApacLiabilityBordereau>(
      'SELECT bordereau_no AS "bordereauNo", liability_ref AS "liabilityRef", created_by AS "createdBy", lien_flag AS "lienFlag" FROM qnm.apac_liability_bordereau WHERE remarks = $1 ORDER BY liability_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacLiabilityBordereau[]> {
    const { rows } = await this.pool.query<ApacLiabilityBordereau>(
      'SELECT bordereau_no AS "bordereauNo", liability_ref AS "liabilityRef", created_by AS "createdBy", lien_flag AS "lienFlag" FROM qnm.apac_liability_bordereau WHERE quantity = $1 ORDER BY liability_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacLiabilityBordereau[]> {
    const { rows } = await this.pool.query<ApacLiabilityBordereau>(
      'SELECT bordereau_no AS "bordereauNo", liability_ref AS "liabilityRef", created_by AS "createdBy", lien_flag AS "lienFlag" FROM qnm.apac_liability_bordereau WHERE created_ts = $1 ORDER BY liability_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Apac liability bordereau screens when the vessel changes flag. */
export function isApacLiabilityBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau reconciles after the broker amends the slip. */
export function isApacLiabilityBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

