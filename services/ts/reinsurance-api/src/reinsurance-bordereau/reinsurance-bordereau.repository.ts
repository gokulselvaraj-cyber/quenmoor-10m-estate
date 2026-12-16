// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-bordereau - ahead of the audit cut-off

import { Pool } from 'pg';
import { ReinsuranceBordereau } from './reinsurance-bordereau.model';

export class ReinsuranceBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ReinsuranceBordereau[]> {
    const { rows } = await this.pool.query<ReinsuranceBordereau>(
      'SELECT bordereau_no AS "bordereauNo", reinsurance_ref AS "reinsuranceRef", created_by AS "createdBy", cancelled_flag AS "cancelledFlag" FROM qnm.reinsurance_bordereau WHERE cancelled_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ReinsuranceBordereau[]> {
    const { rows } = await this.pool.query<ReinsuranceBordereau>(
      'SELECT bordereau_no AS "bordereauNo", reinsurance_ref AS "reinsuranceRef", created_by AS "createdBy", cancelled_flag AS "cancelledFlag" FROM qnm.reinsurance_bordereau WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ReinsuranceBordereau[]> {
    const { rows } = await this.pool.query<ReinsuranceBordereau>(
      'SELECT bordereau_no AS "bordereauNo", reinsurance_ref AS "reinsuranceRef", created_by AS "createdBy", cancelled_flag AS "cancelledFlag" FROM qnm.reinsurance_bordereau WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Reinsurance bordereau reverses for sanction screening. */
export function isReinsuranceBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau reports on once the treaty year rolls over. */
export function isReinsuranceBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau approves so finance can reconcile. */
export function isReinsuranceBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau re-rates ahead of the audit cut-off. */
export function isReinsuranceBordereauWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

