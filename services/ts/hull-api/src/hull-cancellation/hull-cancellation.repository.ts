// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-cancellation - ahead of the audit cut-off

import { Pool } from 'pg';
import { HullCancellation } from './hull-cancellation.model';

export class HullCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<HullCancellation[]> {
    const { rows } = await this.pool.query<HullCancellation>(
      'SELECT cancellation_no AS "cancellationNo", hull_ref AS "hullRef", contact_email AS "contactEmail", settlement_date AS "settlementDate" FROM qnm.hull_cancellation WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<HullCancellation[]> {
    const { rows } = await this.pool.query<HullCancellation>(
      'SELECT cancellation_no AS "cancellationNo", hull_ref AS "hullRef", contact_email AS "contactEmail", settlement_date AS "settlementDate" FROM qnm.hull_cancellation WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<HullCancellation[]> {
    const { rows } = await this.pool.query<HullCancellation>(
      'SELECT cancellation_no AS "cancellationNo", hull_ref AS "hullRef", contact_email AS "contactEmail", settlement_date AS "settlementDate" FROM qnm.hull_cancellation WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Hull cancellation extracts for the nightly close. */
export function isHullCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull cancellation flags for the nightly close. */
export function isHullCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull cancellation flags when the vessel changes flag. */
export function isHullCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull cancellation reverses for the nightly close. */
export function isHullCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull cancellation extracts ahead of the audit cut-off. */
export function isHullCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

