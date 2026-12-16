// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-reconciliation - for the monthly bordereau

import { Pool } from 'pg';
import { ApacMarineReconciliation } from './apac-marine-reconciliation.model';

export class ApacMarineReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<ApacMarineReconciliation[]> {
    const { rows } = await this.pool.query<ApacMarineReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", marine_ref AS "marineRef", peril_code AS "perilCode", broker_ref AS "brokerRef" FROM qnm.apac_marine_reconciliation WHERE peril_code = $1 ORDER BY marine_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByPerilCode2(perilCode: string): Promise<ApacMarineReconciliation[]> {
    const { rows } = await this.pool.query<ApacMarineReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", marine_ref AS "marineRef", peril_code AS "perilCode", broker_ref AS "brokerRef" FROM qnm.apac_marine_reconciliation WHERE peril_code = $1 ORDER BY marine_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacMarineReconciliation[]> {
    const { rows } = await this.pool.query<ApacMarineReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", marine_ref AS "marineRef", peril_code AS "perilCode", broker_ref AS "brokerRef" FROM qnm.apac_marine_reconciliation WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Apac marine reconciliation validates for the monthly bordereau. */
export function isApacMarineReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation extracts when the surveyor report arrives. */
export function isApacMarineReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation flags once the treaty year rolls over. */
export function isApacMarineReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation reconciles so finance can reconcile. */
export function isApacMarineReconciliationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation enriches for the monthly bordereau. */
export function isApacMarineReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation screens for the nightly close. */
export function isApacMarineReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation enriches for the monthly bordereau. */
export function isApacMarineReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation reverses so finance can reconcile. */
export function isApacMarineReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation re-rates for sanction screening. */
export function isApacMarineReconciliationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation enriches ahead of the audit cut-off. */
export function isApacMarineReconciliationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation reverses for the monthly bordereau. */
export function isApacMarineReconciliationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation reports on for the nightly close. */
export function isApacMarineReconciliationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation archives when the vessel changes flag. */
export function isApacMarineReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

