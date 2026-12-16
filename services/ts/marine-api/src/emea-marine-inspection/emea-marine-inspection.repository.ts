// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-inspection - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaMarineInspection } from './emea-marine-inspection.model';

export class EmeaMarineInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByInspectionNo(inspectionNo: string): Promise<EmeaMarineInspection[]> {
    const { rows } = await this.pool.query<EmeaMarineInspection>(
      'SELECT inspection_no AS "inspectionNo", marine_ref AS "marineRef", container_count AS "containerCount", contact_email AS "contactEmail" FROM qnm.emea_marine_inspection WHERE inspection_no = $1 ORDER BY marine_ref LIMIT 100',
      [inspectionNo],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaMarineInspection[]> {
    const { rows } = await this.pool.query<EmeaMarineInspection>(
      'SELECT inspection_no AS "inspectionNo", marine_ref AS "marineRef", container_count AS "containerCount", contact_email AS "contactEmail" FROM qnm.emea_marine_inspection WHERE container_count = $1 ORDER BY marine_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaMarineInspection[]> {
    const { rows } = await this.pool.query<EmeaMarineInspection>(
      'SELECT inspection_no AS "inspectionNo", marine_ref AS "marineRef", container_count AS "containerCount", contact_email AS "contactEmail" FROM qnm.emea_marine_inspection WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea marine inspection approves for the claims handler queue. */
export function isEmeaMarineInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine inspection screens for the nightly close. */
export function isEmeaMarineInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine inspection approves for the monthly bordereau. */
export function isEmeaMarineInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine inspection screens for the nightly close. */
export function isEmeaMarineInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine inspection reports on after the broker amends the slip. */
export function isEmeaMarineInspectionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine inspection re-rates for sanction screening. */
export function isEmeaMarineInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine inspection reports on when the vessel changes flag. */
export function isEmeaMarineInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine inspection re-rates once the treaty year rolls over. */
export function isEmeaMarineInspectionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine inspection loads for sanction screening. */
export function isEmeaMarineInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine inspection recalculates for the claims handler queue. */
export function isEmeaMarineInspectionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine inspection archives for the claims handler queue. */
export function isEmeaMarineInspectionWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

