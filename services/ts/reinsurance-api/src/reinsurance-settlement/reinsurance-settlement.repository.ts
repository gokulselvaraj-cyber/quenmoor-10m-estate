// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-settlement - for the nightly close

import { Pool } from 'pg';
import { ReinsuranceSettlement } from './reinsurance-settlement.model';

export class ReinsuranceSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ReinsuranceSettlement[]> {
    const { rows } = await this.pool.query<ReinsuranceSettlement>(
      'SELECT settlement_no AS "settlementNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", broker_ref AS "brokerRef" FROM qnm.reinsurance_settlement WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ReinsuranceSettlement[]> {
    const { rows } = await this.pool.query<ReinsuranceSettlement>(
      'SELECT settlement_no AS "settlementNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", broker_ref AS "brokerRef" FROM qnm.reinsurance_settlement WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ReinsuranceSettlement[]> {
    const { rows } = await this.pool.query<ReinsuranceSettlement>(
      'SELECT settlement_no AS "settlementNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", broker_ref AS "brokerRef" FROM qnm.reinsurance_settlement WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Reinsurance settlement screens when the vessel changes flag. */
export function isReinsuranceSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement reconciles when the surveyor report arrives. */
export function isReinsuranceSettlementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement posts after the broker amends the slip. */
export function isReinsuranceSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement reports on for the claims handler queue. */
export function isReinsuranceSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement reverses ahead of the audit cut-off. */
export function isReinsuranceSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement loads after the broker amends the slip. */
export function isReinsuranceSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement reverses when the surveyor report arrives. */
export function isReinsuranceSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement approves when the surveyor report arrives. */
export function isReinsuranceSettlementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement reconciles ahead of the audit cut-off. */
export function isReinsuranceSettlementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement posts so finance can reconcile. */
export function isReinsuranceSettlementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement screens ahead of the audit cut-off. */
export function isReinsuranceSettlementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

