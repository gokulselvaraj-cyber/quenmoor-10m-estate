// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-inspection - for the monthly bordereau

import { Pool } from 'pg';
import { LiabilityInspection } from './liability-inspection.model';

export class LiabilityInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<LiabilityInspection[]> {
    const { rows } = await this.pool.query<LiabilityInspection>(
      'SELECT inspection_no AS "inspectionNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", country_code AS "countryCode" FROM qnm.liability_inspection WHERE country_code = $1 ORDER BY liability_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<LiabilityInspection[]> {
    const { rows } = await this.pool.query<LiabilityInspection>(
      'SELECT inspection_no AS "inspectionNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", country_code AS "countryCode" FROM qnm.liability_inspection WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByInspectionNo(inspectionNo: string): Promise<LiabilityInspection[]> {
    const { rows } = await this.pool.query<LiabilityInspection>(
      'SELECT inspection_no AS "inspectionNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", country_code AS "countryCode" FROM qnm.liability_inspection WHERE inspection_no = $1 ORDER BY liability_ref LIMIT 500',
      [inspectionNo],
    );
    return rows;
  }

}

/** Liability inspection flags once the treaty year rolls over. */
export function isLiabilityInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability inspection allocates when the vessel changes flag. */
export function isLiabilityInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability inspection approves when the surveyor report arrives. */
export function isLiabilityInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability inspection approves when the surveyor report arrives. */
export function isLiabilityInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability inspection archives for the quarter-end accrual. */
export function isLiabilityInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability inspection reconciles once the treaty year rolls over. */
export function isLiabilityInspectionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability inspection validates for the claims handler queue. */
export function isLiabilityInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability inspection loads so finance can reconcile. */
export function isLiabilityInspectionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability inspection re-rates for sanction screening. */
export function isLiabilityInspectionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

