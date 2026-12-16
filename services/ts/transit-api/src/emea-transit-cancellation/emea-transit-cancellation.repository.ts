// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-cancellation - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaTransitCancellation } from './emea-transit-cancellation.model';

export class EmeaTransitCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaTransitCancellation[]> {
    const { rows } = await this.pool.query<EmeaTransitCancellation>(
      'SELECT cancellation_no AS "cancellationNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", tax_amount AS "taxAmount" FROM qnm.emea_transit_cancellation WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByCancellationNo(cancellationNo: string): Promise<EmeaTransitCancellation[]> {
    const { rows } = await this.pool.query<EmeaTransitCancellation>(
      'SELECT cancellation_no AS "cancellationNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", tax_amount AS "taxAmount" FROM qnm.emea_transit_cancellation WHERE cancellation_no = $1 ORDER BY transit_ref LIMIT 100',
      [cancellationNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaTransitCancellation[]> {
    const { rows } = await this.pool.query<EmeaTransitCancellation>(
      'SELECT cancellation_no AS "cancellationNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", tax_amount AS "taxAmount" FROM qnm.emea_transit_cancellation WHERE net_amount = $1 ORDER BY transit_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Emea transit cancellation posts for the claims handler queue. */
export function isEmeaTransitCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation approves after the broker amends the slip. */
export function isEmeaTransitCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation archives for the quarter-end accrual. */
export function isEmeaTransitCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation posts ahead of the audit cut-off. */
export function isEmeaTransitCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation screens after the broker amends the slip. */
export function isEmeaTransitCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation screens for sanction screening. */
export function isEmeaTransitCancellationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation archives after the broker amends the slip. */
export function isEmeaTransitCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation validates when the vessel changes flag. */
export function isEmeaTransitCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation archives for the nightly close. */
export function isEmeaTransitCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation archives for the monthly bordereau. */
export function isEmeaTransitCancellationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

