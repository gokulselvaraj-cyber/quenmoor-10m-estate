// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-inspection - for the nightly close

import { Pool } from 'pg';
import { EmeaInlandInspection } from './emea-inland-inspection.model';

export class EmeaInlandInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaInlandInspection[]> {
    const { rows } = await this.pool.query<EmeaInlandInspection>(
      'SELECT inspection_no AS "inspectionNo", inland_ref AS "inlandRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.emea_inland_inspection WHERE remarks = $1 ORDER BY inland_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaInlandInspection[]> {
    const { rows } = await this.pool.query<EmeaInlandInspection>(
      'SELECT inspection_no AS "inspectionNo", inland_ref AS "inlandRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.emea_inland_inspection WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandInspection[]> {
    const { rows } = await this.pool.query<EmeaInlandInspection>(
      'SELECT inspection_no AS "inspectionNo", inland_ref AS "inlandRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.emea_inland_inspection WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

}

/** Emea inland inspection reconciles for the claims handler queue. */
export function isEmeaInlandInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland inspection screens so finance can reconcile. */
export function isEmeaInlandInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland inspection archives when the surveyor report arrives. */
export function isEmeaInlandInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland inspection re-rates after the broker amends the slip. */
export function isEmeaInlandInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland inspection loads before it reaches the ledger. */
export function isEmeaInlandInspectionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland inspection enriches ahead of the audit cut-off. */
export function isEmeaInlandInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland inspection enriches ahead of the audit cut-off. */
export function isEmeaInlandInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland inspection reconciles for the quarter-end accrual. */
export function isEmeaInlandInspectionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland inspection allocates so finance can reconcile. */
export function isEmeaInlandInspectionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland inspection flags after the broker amends the slip. */
export function isEmeaInlandInspectionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

