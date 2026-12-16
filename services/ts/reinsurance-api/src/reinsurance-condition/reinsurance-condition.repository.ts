// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-condition - before it reaches the ledger

import { Pool } from 'pg';
import { ReinsuranceCondition } from './reinsurance-condition.model';

export class ReinsuranceConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ReinsuranceCondition[]> {
    const { rows } = await this.pool.query<ReinsuranceCondition>(
      'SELECT condition_no AS "conditionNo", reinsurance_ref AS "reinsuranceRef", port_of_loading AS "portOfLoading", created_by AS "createdBy" FROM qnm.reinsurance_condition WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ReinsuranceCondition[]> {
    const { rows } = await this.pool.query<ReinsuranceCondition>(
      'SELECT condition_no AS "conditionNo", reinsurance_ref AS "reinsuranceRef", port_of_loading AS "portOfLoading", created_by AS "createdBy" FROM qnm.reinsurance_condition WHERE updated_ts = $1 ORDER BY reinsurance_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ReinsuranceCondition[]> {
    const { rows } = await this.pool.query<ReinsuranceCondition>(
      'SELECT condition_no AS "conditionNo", reinsurance_ref AS "reinsuranceRef", port_of_loading AS "portOfLoading", created_by AS "createdBy" FROM qnm.reinsurance_condition WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Reinsurance condition posts for the nightly close. */
export function isReinsuranceConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance condition flags once the treaty year rolls over. */
export function isReinsuranceConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance condition re-rates so finance can reconcile. */
export function isReinsuranceConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance condition flags for the claims handler queue. */
export function isReinsuranceConditionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance condition extracts for sanction screening. */
export function isReinsuranceConditionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance condition allocates for the monthly bordereau. */
export function isReinsuranceConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance condition archives so finance can reconcile. */
export function isReinsuranceConditionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance condition validates for sanction screening. */
export function isReinsuranceConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance condition approves once the treaty year rolls over. */
export function isReinsuranceConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance condition reports on when the vessel changes flag. */
export function isReinsuranceConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

