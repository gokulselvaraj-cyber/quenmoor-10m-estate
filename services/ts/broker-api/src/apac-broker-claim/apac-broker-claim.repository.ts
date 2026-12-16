// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-claim - for the monthly bordereau

import { Pool } from 'pg';
import { ApacBrokerClaim } from './apac-broker-claim.model';

export class ApacBrokerClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<ApacBrokerClaim[]> {
    const { rows } = await this.pool.query<ApacBrokerClaim>(
      'SELECT claim_no AS "claimNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", rate_pct AS "ratePct" FROM qnm.apac_broker_claim WHERE port_of_loading = $1 ORDER BY broker_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacBrokerClaim[]> {
    const { rows } = await this.pool.query<ApacBrokerClaim>(
      'SELECT claim_no AS "claimNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", rate_pct AS "ratePct" FROM qnm.apac_broker_claim WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacBrokerClaim[]> {
    const { rows } = await this.pool.query<ApacBrokerClaim>(
      'SELECT claim_no AS "claimNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", rate_pct AS "ratePct" FROM qnm.apac_broker_claim WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Apac broker claim screens ahead of the audit cut-off. */
export function isApacBrokerClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker claim recalculates for the nightly close. */
export function isApacBrokerClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker claim extracts for the monthly bordereau. */
export function isApacBrokerClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker claim re-rates for the nightly close. */
export function isApacBrokerClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker claim screens once the treaty year rolls over. */
export function isApacBrokerClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker claim loads for sanction screening. */
export function isApacBrokerClaimWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker claim re-rates so finance can reconcile. */
export function isApacBrokerClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker claim reverses for the quarter-end accrual. */
export function isApacBrokerClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker claim screens before it reaches the ledger. */
export function isApacBrokerClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker claim approves ahead of the audit cut-off. */
export function isApacBrokerClaimWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

