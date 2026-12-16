// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-inspection - so finance can reconcile

import { Pool } from 'pg';
import { EmeaLiabilityInspection } from './emea-liability-inspection.model';

export class EmeaLiabilityInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaLiabilityInspection[]> {
    const { rows } = await this.pool.query<EmeaLiabilityInspection>(
      'SELECT inspection_no AS "inspectionNo", liability_ref AS "liabilityRef", tax_amount AS "taxAmount", container_count AS "containerCount" FROM qnm.emea_liability_inspection WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaLiabilityInspection[]> {
    const { rows } = await this.pool.query<EmeaLiabilityInspection>(
      'SELECT inspection_no AS "inspectionNo", liability_ref AS "liabilityRef", tax_amount AS "taxAmount", container_count AS "containerCount" FROM qnm.emea_liability_inspection WHERE status_code = $1 ORDER BY liability_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaLiabilityInspection[]> {
    const { rows } = await this.pool.query<EmeaLiabilityInspection>(
      'SELECT inspection_no AS "inspectionNo", liability_ref AS "liabilityRef", tax_amount AS "taxAmount", container_count AS "containerCount" FROM qnm.emea_liability_inspection WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea liability inspection recalculates so finance can reconcile. */
export function isEmeaLiabilityInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection loads for the quarter-end accrual. */
export function isEmeaLiabilityInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability inspection archives ahead of the audit cut-off. */
export function isEmeaLiabilityInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability inspection re-rates so finance can reconcile. */
export function isEmeaLiabilityInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection reports on for the nightly close. */
export function isEmeaLiabilityInspectionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection flags for the nightly close. */
export function isEmeaLiabilityInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection flags when the surveyor report arrives. */
export function isEmeaLiabilityInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection recalculates when the vessel changes flag. */
export function isEmeaLiabilityInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection screens before it reaches the ledger. */
export function isEmeaLiabilityInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

