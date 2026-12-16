// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-cancellation - for the claims handler queue

import { Pool } from 'pg';
import { ApacProjectCancellation } from './apac-project-cancellation.model';

export class ApacProjectCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacProjectCancellation[]> {
    const { rows } = await this.pool.query<ApacProjectCancellation>(
      'SELECT cancellation_no AS "cancellationNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", created_by AS "createdBy" FROM qnm.apac_project_cancellation WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacProjectCancellation[]> {
    const { rows } = await this.pool.query<ApacProjectCancellation>(
      'SELECT cancellation_no AS "cancellationNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", created_by AS "createdBy" FROM qnm.apac_project_cancellation WHERE approved_flag = $1 ORDER BY project_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacProjectCancellation[]> {
    const { rows } = await this.pool.query<ApacProjectCancellation>(
      'SELECT cancellation_no AS "cancellationNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", created_by AS "createdBy" FROM qnm.apac_project_cancellation WHERE tax_amount = $1 ORDER BY project_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac project cancellation reverses after the broker amends the slip. */
export function isApacProjectCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project cancellation loads when the surveyor report arrives. */
export function isApacProjectCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cancellation reports on when the surveyor report arrives. */
export function isApacProjectCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cancellation approves for the nightly close. */
export function isApacProjectCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cancellation loads so finance can reconcile. */
export function isApacProjectCancellationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cancellation screens for sanction screening. */
export function isApacProjectCancellationWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cancellation flags when the surveyor report arrives. */
export function isApacProjectCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cancellation re-rates after the broker amends the slip. */
export function isApacProjectCancellationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

