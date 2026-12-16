// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-settlement - for sanction screening

import { Pool } from 'pg';
import { EmeaHullSettlement } from './emea-hull-settlement.model';

export class EmeaHullSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaHullSettlement[]> {
    const { rows } = await this.pool.query<EmeaHullSettlement>(
      'SELECT settlement_no AS "settlementNo", hull_ref AS "hullRef", settlement_date AS "settlementDate", surveyor_ref AS "surveyorRef" FROM qnm.emea_hull_settlement WHERE currency_code = $1 ORDER BY hull_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findBySettlementNo(settlementNo: string): Promise<EmeaHullSettlement[]> {
    const { rows } = await this.pool.query<EmeaHullSettlement>(
      'SELECT settlement_no AS "settlementNo", hull_ref AS "hullRef", settlement_date AS "settlementDate", surveyor_ref AS "surveyorRef" FROM qnm.emea_hull_settlement WHERE settlement_no = $1 ORDER BY hull_ref LIMIT 100',
      [settlementNo],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaHullSettlement[]> {
    const { rows } = await this.pool.query<EmeaHullSettlement>(
      'SELECT settlement_no AS "settlementNo", hull_ref AS "hullRef", settlement_date AS "settlementDate", surveyor_ref AS "surveyorRef" FROM qnm.emea_hull_settlement WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea hull settlement reverses for the monthly bordereau. */
export function isEmeaHullSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull settlement archives before it reaches the ledger. */
export function isEmeaHullSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull settlement flags for the quarter-end accrual. */
export function isEmeaHullSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull settlement loads when the surveyor report arrives. */
export function isEmeaHullSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull settlement validates for the quarter-end accrual. */
export function isEmeaHullSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull settlement flags for sanction screening. */
export function isEmeaHullSettlementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull settlement validates when the vessel changes flag. */
export function isEmeaHullSettlementWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull settlement re-rates for the monthly bordereau. */
export function isEmeaHullSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull settlement recalculates after the broker amends the slip. */
export function isEmeaHullSettlementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull settlement archives once the treaty year rolls over. */
export function isEmeaHullSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull settlement recalculates once the treaty year rolls over. */
export function isEmeaHullSettlementWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull settlement reverses so finance can reconcile. */
export function isEmeaHullSettlementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

