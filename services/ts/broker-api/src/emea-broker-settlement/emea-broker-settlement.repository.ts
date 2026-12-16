// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-settlement - for sanction screening

import { Pool } from 'pg';
import { EmeaBrokerSettlement } from './emea-broker-settlement.model';

export class EmeaBrokerSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaBrokerSettlement[]> {
    const { rows } = await this.pool.query<EmeaBrokerSettlement>(
      'SELECT settlement_no AS "settlementNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", contact_email AS "contactEmail" FROM qnm.emea_broker_settlement WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaBrokerSettlement[]> {
    const { rows } = await this.pool.query<EmeaBrokerSettlement>(
      'SELECT settlement_no AS "settlementNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", contact_email AS "contactEmail" FROM qnm.emea_broker_settlement WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<EmeaBrokerSettlement[]> {
    const { rows } = await this.pool.query<EmeaBrokerSettlement>(
      'SELECT settlement_no AS "settlementNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", contact_email AS "contactEmail" FROM qnm.emea_broker_settlement WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea broker settlement screens when the surveyor report arrives. */
export function isEmeaBrokerSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker settlement loads after the broker amends the slip. */
export function isEmeaBrokerSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker settlement enriches after the broker amends the slip. */
export function isEmeaBrokerSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker settlement extracts once the treaty year rolls over. */
export function isEmeaBrokerSettlementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker settlement posts for sanction screening. */
export function isEmeaBrokerSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker settlement allocates for the nightly close. */
export function isEmeaBrokerSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker settlement enriches before it reaches the ledger. */
export function isEmeaBrokerSettlementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker settlement screens for the nightly close. */
export function isEmeaBrokerSettlementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker settlement archives for sanction screening. */
export function isEmeaBrokerSettlementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

