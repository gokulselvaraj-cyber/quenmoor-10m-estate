// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-inspection - when the vessel changes flag

import { Pool } from 'pg';
import { ApacLiabilityInspection } from './apac-liability-inspection.model';

export class ApacLiabilityInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacLiabilityInspection[]> {
    const { rows } = await this.pool.query<ApacLiabilityInspection>(
      'SELECT inspection_no AS "inspectionNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", port_of_loading AS "portOfLoading" FROM qnm.apac_liability_inspection WHERE status_code = $1 ORDER BY liability_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacLiabilityInspection[]> {
    const { rows } = await this.pool.query<ApacLiabilityInspection>(
      'SELECT inspection_no AS "inspectionNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", port_of_loading AS "portOfLoading" FROM qnm.apac_liability_inspection WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<ApacLiabilityInspection[]> {
    const { rows } = await this.pool.query<ApacLiabilityInspection>(
      'SELECT inspection_no AS "inspectionNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", port_of_loading AS "portOfLoading" FROM qnm.apac_liability_inspection WHERE status_code = $1 ORDER BY liability_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Apac liability inspection allocates for sanction screening. */
export function isApacLiabilityInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability inspection enriches for the quarter-end accrual. */
export function isApacLiabilityInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability inspection allocates once the treaty year rolls over. */
export function isApacLiabilityInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection approves when the surveyor report arrives. */
export function isApacLiabilityInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection reverses for the claims handler queue. */
export function isApacLiabilityInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection enriches so finance can reconcile. */
export function isApacLiabilityInspectionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

