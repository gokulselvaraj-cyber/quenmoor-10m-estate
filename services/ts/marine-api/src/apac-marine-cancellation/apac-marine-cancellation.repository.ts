// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-cancellation - for the monthly bordereau

import { Pool } from 'pg';
import { ApacMarineCancellation } from './apac-marine-cancellation.model';

export class ApacMarineCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<ApacMarineCancellation[]> {
    const { rows } = await this.pool.query<ApacMarineCancellation>(
      'SELECT cancellation_no AS "cancellationNo", marine_ref AS "marineRef", priority AS "priority", cargo_class AS "cargoClass" FROM qnm.apac_marine_cancellation WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacMarineCancellation[]> {
    const { rows } = await this.pool.query<ApacMarineCancellation>(
      'SELECT cancellation_no AS "cancellationNo", marine_ref AS "marineRef", priority AS "priority", cargo_class AS "cargoClass" FROM qnm.apac_marine_cancellation WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<ApacMarineCancellation[]> {
    const { rows } = await this.pool.query<ApacMarineCancellation>(
      'SELECT cancellation_no AS "cancellationNo", marine_ref AS "marineRef", priority AS "priority", cargo_class AS "cargoClass" FROM qnm.apac_marine_cancellation WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

}

/** Apac marine cancellation recalculates when the vessel changes flag. */
export function isApacMarineCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation flags when the surveyor report arrives. */
export function isApacMarineCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation validates so finance can reconcile. */
export function isApacMarineCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation flags when the vessel changes flag. */
export function isApacMarineCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation screens once the treaty year rolls over. */
export function isApacMarineCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation reconciles so finance can reconcile. */
export function isApacMarineCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation reverses for the nightly close. */
export function isApacMarineCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation reports on ahead of the audit cut-off. */
export function isApacMarineCancellationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation validates for the monthly bordereau. */
export function isApacMarineCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

