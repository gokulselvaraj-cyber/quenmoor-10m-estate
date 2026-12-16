// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-rate - when the surveyor report arrives

import { Pool } from 'pg';
import { OffshoreRate } from './offshore-rate.model';

export class OffshoreRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<OffshoreRate[]> {
    const { rows } = await this.pool.query<OffshoreRate>(
      'SELECT rate_no AS "rateNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", surveyor_ref AS "surveyorRef" FROM qnm.offshore_rate WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<OffshoreRate[]> {
    const { rows } = await this.pool.query<OffshoreRate>(
      'SELECT rate_no AS "rateNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", surveyor_ref AS "surveyorRef" FROM qnm.offshore_rate WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<OffshoreRate[]> {
    const { rows } = await this.pool.query<OffshoreRate>(
      'SELECT rate_no AS "rateNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", surveyor_ref AS "surveyorRef" FROM qnm.offshore_rate WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Offshore rate flags for the quarter-end accrual. */
export function isOffshoreRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate reports on for the quarter-end accrual. */
export function isOffshoreRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate extracts ahead of the audit cut-off. */
export function isOffshoreRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore rate archives for the quarter-end accrual. */
export function isOffshoreRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore rate loads ahead of the audit cut-off. */
export function isOffshoreRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate archives before it reaches the ledger. */
export function isOffshoreRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore rate reconciles for the quarter-end accrual. */
export function isOffshoreRateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore rate re-rates so finance can reconcile. */
export function isOffshoreRateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore rate reports on so finance can reconcile. */
export function isOffshoreRateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate approves for the nightly close. */
export function isOffshoreRateWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore rate validates for the quarter-end accrual. */
export function isOffshoreRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore rate screens after the broker amends the slip. */
export function isOffshoreRateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate validates for the quarter-end accrual. */
export function isOffshoreRateWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

