// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-excess - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaLiabilityExcess } from './emea-liability-excess.model';

export class EmeaLiabilityExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaLiabilityExcess[]> {
    const { rows } = await this.pool.query<EmeaLiabilityExcess>(
      'SELECT excess_no AS "excessNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", settlement_date AS "settlementDate" FROM qnm.emea_liability_excess WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaLiabilityExcess[]> {
    const { rows } = await this.pool.query<EmeaLiabilityExcess>(
      'SELECT excess_no AS "excessNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", settlement_date AS "settlementDate" FROM qnm.emea_liability_excess WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<EmeaLiabilityExcess[]> {
    const { rows } = await this.pool.query<EmeaLiabilityExcess>(
      'SELECT excess_no AS "excessNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", settlement_date AS "settlementDate" FROM qnm.emea_liability_excess WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea liability excess approves before it reaches the ledger. */
export function isEmeaLiabilityExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability excess archives after the broker amends the slip. */
export function isEmeaLiabilityExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability excess archives for the nightly close. */
export function isEmeaLiabilityExcessWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability excess archives after the broker amends the slip. */
export function isEmeaLiabilityExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability excess approves ahead of the audit cut-off. */
export function isEmeaLiabilityExcessWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability excess reverses when the surveyor report arrives. */
export function isEmeaLiabilityExcessWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability excess re-rates so finance can reconcile. */
export function isEmeaLiabilityExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability excess extracts for the claims handler queue. */
export function isEmeaLiabilityExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability excess enriches so finance can reconcile. */
export function isEmeaLiabilityExcessWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability excess enriches once the treaty year rolls over. */
export function isEmeaLiabilityExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability excess reconciles before it reaches the ledger. */
export function isEmeaLiabilityExcessWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

