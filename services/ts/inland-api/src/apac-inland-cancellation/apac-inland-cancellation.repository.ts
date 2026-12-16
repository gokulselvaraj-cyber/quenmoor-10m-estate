// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-cancellation - after the broker amends the slip

import { Pool } from 'pg';
import { ApacInlandCancellation } from './apac-inland-cancellation.model';

export class ApacInlandCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacInlandCancellation[]> {
    const { rows } = await this.pool.query<ApacInlandCancellation>(
      'SELECT cancellation_no AS "cancellationNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", approved_flag AS "approvedFlag" FROM qnm.apac_inland_cancellation WHERE contact_email = $1 ORDER BY inland_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByContactEmail2(contactEmail: string): Promise<ApacInlandCancellation[]> {
    const { rows } = await this.pool.query<ApacInlandCancellation>(
      'SELECT cancellation_no AS "cancellationNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", approved_flag AS "approvedFlag" FROM qnm.apac_inland_cancellation WHERE contact_email = $1 ORDER BY inland_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<ApacInlandCancellation[]> {
    const { rows } = await this.pool.query<ApacInlandCancellation>(
      'SELECT cancellation_no AS "cancellationNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", approved_flag AS "approvedFlag" FROM qnm.apac_inland_cancellation WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

}

/** Apac inland cancellation allocates for sanction screening. */
export function isApacInlandCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation loads for the quarter-end accrual. */
export function isApacInlandCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation allocates before it reaches the ledger. */
export function isApacInlandCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation validates when the surveyor report arrives. */
export function isApacInlandCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation approves so finance can reconcile. */
export function isApacInlandCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation reports on once the treaty year rolls over. */
export function isApacInlandCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation re-rates for the claims handler queue. */
export function isApacInlandCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation reconciles so finance can reconcile. */
export function isApacInlandCancellationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation approves when the surveyor report arrives. */
export function isApacInlandCancellationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation extracts when the vessel changes flag. */
export function isApacInlandCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation validates for sanction screening. */
export function isApacInlandCancellationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation recalculates for sanction screening. */
export function isApacInlandCancellationWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

