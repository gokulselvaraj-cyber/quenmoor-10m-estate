// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-cancellation - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacCargoCancellation } from './apac-cargo-cancellation.model';

export class ApacCargoCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<ApacCargoCancellation[]> {
    const { rows } = await this.pool.query<ApacCargoCancellation>(
      'SELECT cancellation_no AS "cancellationNo", cargo_ref AS "cargoRef", line_count AS "lineCount", sum_insured AS "sumInsured" FROM qnm.apac_cargo_cancellation WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacCargoCancellation[]> {
    const { rows } = await this.pool.query<ApacCargoCancellation>(
      'SELECT cancellation_no AS "cancellationNo", cargo_ref AS "cargoRef", line_count AS "lineCount", sum_insured AS "sumInsured" FROM qnm.apac_cargo_cancellation WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacCargoCancellation[]> {
    const { rows } = await this.pool.query<ApacCargoCancellation>(
      'SELECT cancellation_no AS "cancellationNo", cargo_ref AS "cargoRef", line_count AS "lineCount", sum_insured AS "sumInsured" FROM qnm.apac_cargo_cancellation WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac cargo cancellation reports on for the quarter-end accrual. */
export function isApacCargoCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation screens after the broker amends the slip. */
export function isApacCargoCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation reports on before it reaches the ledger. */
export function isApacCargoCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation reverses for the monthly bordereau. */
export function isApacCargoCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation reverses so finance can reconcile. */
export function isApacCargoCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation reverses for the claims handler queue. */
export function isApacCargoCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation screens for the monthly bordereau. */
export function isApacCargoCancellationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation flags once the treaty year rolls over. */
export function isApacCargoCancellationWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation re-rates before it reaches the ledger. */
export function isApacCargoCancellationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation re-rates for the quarter-end accrual. */
export function isApacCargoCancellationWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

