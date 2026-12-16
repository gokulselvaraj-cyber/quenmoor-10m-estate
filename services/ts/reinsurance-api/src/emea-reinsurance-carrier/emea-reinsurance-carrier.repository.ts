// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-carrier - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaReinsuranceCarrier } from './emea-reinsurance-carrier.model';

export class EmeaReinsuranceCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaReinsuranceCarrier[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCarrier>(
      'SELECT carrier_no AS "carrierNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", net_amount AS "netAmount" FROM qnm.emea_reinsurance_carrier WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaReinsuranceCarrier[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCarrier>(
      'SELECT carrier_no AS "carrierNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", net_amount AS "netAmount" FROM qnm.emea_reinsurance_carrier WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsuranceCarrier[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCarrier>(
      'SELECT carrier_no AS "carrierNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", net_amount AS "netAmount" FROM qnm.emea_reinsurance_carrier WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

}

/** Emea reinsurance carrier loads after the broker amends the slip. */
export function isEmeaReinsuranceCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier extracts for the nightly close. */
export function isEmeaReinsuranceCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier loads for the claims handler queue. */
export function isEmeaReinsuranceCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier loads once the treaty year rolls over. */
export function isEmeaReinsuranceCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier screens when the surveyor report arrives. */
export function isEmeaReinsuranceCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier screens for the monthly bordereau. */
export function isEmeaReinsuranceCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier extracts ahead of the audit cut-off. */
export function isEmeaReinsuranceCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

