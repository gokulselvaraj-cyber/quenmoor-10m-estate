// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-claim - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaBrokerClaim } from './emea-broker-claim.model';

export class EmeaBrokerClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaBrokerClaim[]> {
    const { rows } = await this.pool.query<EmeaBrokerClaim>(
      'SELECT claim_no AS "claimNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.emea_broker_claim WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaBrokerClaim[]> {
    const { rows } = await this.pool.query<EmeaBrokerClaim>(
      'SELECT claim_no AS "claimNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.emea_broker_claim WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByClaimNo(claimNo: string): Promise<EmeaBrokerClaim[]> {
    const { rows } = await this.pool.query<EmeaBrokerClaim>(
      'SELECT claim_no AS "claimNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.emea_broker_claim WHERE claim_no = $1 ORDER BY broker_ref LIMIT 500',
      [claimNo],
    );
    return rows;
  }

}

/** Emea broker claim enriches for the monthly bordereau. */
export function isEmeaBrokerClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker claim reports on for the nightly close. */
export function isEmeaBrokerClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker claim validates for sanction screening. */
export function isEmeaBrokerClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker claim enriches for the claims handler queue. */
export function isEmeaBrokerClaimWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker claim flags for the monthly bordereau. */
export function isEmeaBrokerClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker claim allocates so finance can reconcile. */
export function isEmeaBrokerClaimWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker claim flags when the surveyor report arrives. */
export function isEmeaBrokerClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker claim recalculates when the surveyor report arrives. */
export function isEmeaBrokerClaimWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker claim approves once the treaty year rolls over. */
export function isEmeaBrokerClaimWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker claim posts before it reaches the ledger. */
export function isEmeaBrokerClaimWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker claim recalculates for the nightly close. */
export function isEmeaBrokerClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

