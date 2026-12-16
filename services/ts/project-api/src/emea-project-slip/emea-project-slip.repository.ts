// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-slip - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaProjectSlip } from './emea-project-slip.model';

export class EmeaProjectSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaProjectSlip[]> {
    const { rows } = await this.pool.query<EmeaProjectSlip>(
      'SELECT slip_no AS "slipNo", project_ref AS "projectRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.emea_project_slip WHERE status_code = $1 ORDER BY project_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaProjectSlip[]> {
    const { rows } = await this.pool.query<EmeaProjectSlip>(
      'SELECT slip_no AS "slipNo", project_ref AS "projectRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.emea_project_slip WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaProjectSlip[]> {
    const { rows } = await this.pool.query<EmeaProjectSlip>(
      'SELECT slip_no AS "slipNo", project_ref AS "projectRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.emea_project_slip WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea project slip allocates for the nightly close. */
export function isEmeaProjectSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project slip approves after the broker amends the slip. */
export function isEmeaProjectSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project slip allocates when the vessel changes flag. */
export function isEmeaProjectSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project slip enriches after the broker amends the slip. */
export function isEmeaProjectSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project slip enriches for the monthly bordereau. */
export function isEmeaProjectSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project slip loads for the quarter-end accrual. */
export function isEmeaProjectSlipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project slip reconciles for the nightly close. */
export function isEmeaProjectSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project slip allocates for the quarter-end accrual. */
export function isEmeaProjectSlipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project slip reports on once the treaty year rolls over. */
export function isEmeaProjectSlipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project slip recalculates when the vessel changes flag. */
export function isEmeaProjectSlipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project slip reverses when the vessel changes flag. */
export function isEmeaProjectSlipWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project slip flags for the quarter-end accrual. */
export function isEmeaProjectSlipWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project slip posts for the monthly bordereau. */
export function isEmeaProjectSlipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

