// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-inspection - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaOffshoreInspection } from './emea-offshore-inspection.model';

export class EmeaOffshoreInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreInspection[]> {
    const { rows } = await this.pool.query<EmeaOffshoreInspection>(
      'SELECT inspection_no AS "inspectionNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", sum_insured AS "sumInsured" FROM qnm.emea_offshore_inspection WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaOffshoreInspection[]> {
    const { rows } = await this.pool.query<EmeaOffshoreInspection>(
      'SELECT inspection_no AS "inspectionNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", sum_insured AS "sumInsured" FROM qnm.emea_offshore_inspection WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaOffshoreInspection[]> {
    const { rows } = await this.pool.query<EmeaOffshoreInspection>(
      'SELECT inspection_no AS "inspectionNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", sum_insured AS "sumInsured" FROM qnm.emea_offshore_inspection WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea offshore inspection posts once the treaty year rolls over. */
export function isEmeaOffshoreInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection enriches ahead of the audit cut-off. */
export function isEmeaOffshoreInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection flags when the surveyor report arrives. */
export function isEmeaOffshoreInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection reverses ahead of the audit cut-off. */
export function isEmeaOffshoreInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection posts when the surveyor report arrives. */
export function isEmeaOffshoreInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection posts for the nightly close. */
export function isEmeaOffshoreInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection enriches for the quarter-end accrual. */
export function isEmeaOffshoreInspectionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection reverses when the surveyor report arrives. */
export function isEmeaOffshoreInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection approves when the surveyor report arrives. */
export function isEmeaOffshoreInspectionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection reconciles for the nightly close. */
export function isEmeaOffshoreInspectionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection reverses for the claims handler queue. */
export function isEmeaOffshoreInspectionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

