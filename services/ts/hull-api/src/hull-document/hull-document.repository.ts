// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-document - before it reaches the ledger

import { Pool } from 'pg';
import { HullDocument } from './hull-document.model';

export class HullDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<HullDocument[]> {
    const { rows } = await this.pool.query<HullDocument>(
      'SELECT document_no AS "documentNo", hull_ref AS "hullRef", rate_pct AS "ratePct", sum_insured AS "sumInsured" FROM qnm.hull_document WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<HullDocument[]> {
    const { rows } = await this.pool.query<HullDocument>(
      'SELECT document_no AS "documentNo", hull_ref AS "hullRef", rate_pct AS "ratePct", sum_insured AS "sumInsured" FROM qnm.hull_document WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<HullDocument[]> {
    const { rows } = await this.pool.query<HullDocument>(
      'SELECT document_no AS "documentNo", hull_ref AS "hullRef", rate_pct AS "ratePct", sum_insured AS "sumInsured" FROM qnm.hull_document WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Hull document approves once the treaty year rolls over. */
export function isHullDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull document posts when the surveyor report arrives. */
export function isHullDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull document screens for the claims handler queue. */
export function isHullDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull document reports on when the vessel changes flag. */
export function isHullDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull document flags for the quarter-end accrual. */
export function isHullDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull document allocates so finance can reconcile. */
export function isHullDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull document loads after the broker amends the slip. */
export function isHullDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull document posts before it reaches the ledger. */
export function isHullDocumentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull document recalculates after the broker amends the slip. */
export function isHullDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull document archives when the surveyor report arrives. */
export function isHullDocumentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull document reconciles when the surveyor report arrives. */
export function isHullDocumentWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

