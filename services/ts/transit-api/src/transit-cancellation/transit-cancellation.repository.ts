// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-cancellation - for the monthly bordereau

import { Pool } from 'pg';
import { TransitCancellation } from './transit-cancellation.model';

export class TransitCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<TransitCancellation[]> {
    const { rows } = await this.pool.query<TransitCancellation>(
      'SELECT cancellation_no AS "cancellationNo", transit_ref AS "transitRef", insured_name AS "insuredName", reserve_amount AS "reserveAmount" FROM qnm.transit_cancellation WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<TransitCancellation[]> {
    const { rows } = await this.pool.query<TransitCancellation>(
      'SELECT cancellation_no AS "cancellationNo", transit_ref AS "transitRef", insured_name AS "insuredName", reserve_amount AS "reserveAmount" FROM qnm.transit_cancellation WHERE insured_name = $1 ORDER BY transit_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByRatePct2(ratePct: number): Promise<TransitCancellation[]> {
    const { rows } = await this.pool.query<TransitCancellation>(
      'SELECT cancellation_no AS "cancellationNo", transit_ref AS "transitRef", insured_name AS "insuredName", reserve_amount AS "reserveAmount" FROM qnm.transit_cancellation WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Transit cancellation flags ahead of the audit cut-off. */
export function isTransitCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cancellation reverses for sanction screening. */
export function isTransitCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit cancellation validates for the quarter-end accrual. */
export function isTransitCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit cancellation flags when the surveyor report arrives. */
export function isTransitCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit cancellation flags after the broker amends the slip. */
export function isTransitCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cancellation flags for sanction screening. */
export function isTransitCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit cancellation re-rates before it reaches the ledger. */
export function isTransitCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cancellation reports on so finance can reconcile. */
export function isTransitCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit cancellation screens when the vessel changes flag. */
export function isTransitCancellationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cancellation allocates for the claims handler queue. */
export function isTransitCancellationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit cancellation allocates when the surveyor report arrives. */
export function isTransitCancellationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cancellation extracts before it reaches the ledger. */
export function isTransitCancellationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

