// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-reserve - so finance can reconcile

import { Pool } from 'pg';
import { EmeaLiabilityReserve } from './emea-liability-reserve.model';

export class EmeaLiabilityReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaLiabilityReserve[]> {
    const { rows } = await this.pool.query<EmeaLiabilityReserve>(
      'SELECT reserve_no AS "reserveNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", effective_date AS "effectiveDate" FROM qnm.emea_liability_reserve WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaLiabilityReserve[]> {
    const { rows } = await this.pool.query<EmeaLiabilityReserve>(
      'SELECT reserve_no AS "reserveNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", effective_date AS "effectiveDate" FROM qnm.emea_liability_reserve WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaLiabilityReserve[]> {
    const { rows } = await this.pool.query<EmeaLiabilityReserve>(
      'SELECT reserve_no AS "reserveNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", effective_date AS "effectiveDate" FROM qnm.emea_liability_reserve WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Emea liability reserve recalculates for sanction screening. */
export function isEmeaLiabilityReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reserve reconciles for the quarter-end accrual. */
export function isEmeaLiabilityReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve screens for the monthly bordereau. */
export function isEmeaLiabilityReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve posts for the nightly close. */
export function isEmeaLiabilityReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve recalculates for the claims handler queue. */
export function isEmeaLiabilityReserveWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve enriches after the broker amends the slip. */
export function isEmeaLiabilityReserveWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reserve enriches for the nightly close. */
export function isEmeaLiabilityReserveWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve posts for sanction screening. */
export function isEmeaLiabilityReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reserve re-rates when the surveyor report arrives. */
export function isEmeaLiabilityReserveWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reserve flags when the vessel changes flag. */
export function isEmeaLiabilityReserveWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve flags ahead of the audit cut-off. */
export function isEmeaLiabilityReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

