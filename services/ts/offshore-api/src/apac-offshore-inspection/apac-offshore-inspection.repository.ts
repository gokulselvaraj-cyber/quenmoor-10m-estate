// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-inspection - so finance can reconcile

import { Pool } from 'pg';
import { ApacOffshoreInspection } from './apac-offshore-inspection.model';

export class ApacOffshoreInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacOffshoreInspection[]> {
    const { rows } = await this.pool.query<ApacOffshoreInspection>(
      'SELECT inspection_no AS "inspectionNo", offshore_ref AS "offshoreRef", port_of_discharge AS "portOfDischarge", updated_ts AS "updatedTs" FROM qnm.apac_offshore_inspection WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacOffshoreInspection[]> {
    const { rows } = await this.pool.query<ApacOffshoreInspection>(
      'SELECT inspection_no AS "inspectionNo", offshore_ref AS "offshoreRef", port_of_discharge AS "portOfDischarge", updated_ts AS "updatedTs" FROM qnm.apac_offshore_inspection WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacOffshoreInspection[]> {
    const { rows } = await this.pool.query<ApacOffshoreInspection>(
      'SELECT inspection_no AS "inspectionNo", offshore_ref AS "offshoreRef", port_of_discharge AS "portOfDischarge", updated_ts AS "updatedTs" FROM qnm.apac_offshore_inspection WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Apac offshore inspection reconciles before it reaches the ledger. */
export function isApacOffshoreInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection archives ahead of the audit cut-off. */
export function isApacOffshoreInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection re-rates for sanction screening. */
export function isApacOffshoreInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection reports on for the claims handler queue. */
export function isApacOffshoreInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection reconciles so finance can reconcile. */
export function isApacOffshoreInspectionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection reverses after the broker amends the slip. */
export function isApacOffshoreInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection screens after the broker amends the slip. */
export function isApacOffshoreInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

