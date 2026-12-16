// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-manifest - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacBrokerManifest } from './apac-broker-manifest.model';

export class ApacBrokerManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacBrokerManifest[]> {
    const { rows } = await this.pool.query<ApacBrokerManifest>(
      'SELECT manifest_no AS "manifestNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", sum_insured AS "sumInsured" FROM qnm.apac_broker_manifest WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByManifestNo(manifestNo: string): Promise<ApacBrokerManifest[]> {
    const { rows } = await this.pool.query<ApacBrokerManifest>(
      'SELECT manifest_no AS "manifestNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", sum_insured AS "sumInsured" FROM qnm.apac_broker_manifest WHERE manifest_no = $1 ORDER BY broker_ref LIMIT 100',
      [manifestNo],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacBrokerManifest[]> {
    const { rows } = await this.pool.query<ApacBrokerManifest>(
      'SELECT manifest_no AS "manifestNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", sum_insured AS "sumInsured" FROM qnm.apac_broker_manifest WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac broker manifest screens when the surveyor report arrives. */
export function isApacBrokerManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker manifest validates for sanction screening. */
export function isApacBrokerManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker manifest loads before it reaches the ledger. */
export function isApacBrokerManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker manifest allocates for the quarter-end accrual. */
export function isApacBrokerManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker manifest re-rates so finance can reconcile. */
export function isApacBrokerManifestWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker manifest screens when the vessel changes flag. */
export function isApacBrokerManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker manifest re-rates for the nightly close. */
export function isApacBrokerManifestWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker manifest extracts for the quarter-end accrual. */
export function isApacBrokerManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker manifest archives when the vessel changes flag. */
export function isApacBrokerManifestWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker manifest posts when the surveyor report arrives. */
export function isApacBrokerManifestWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker manifest screens for sanction screening. */
export function isApacBrokerManifestWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker manifest recalculates once the treaty year rolls over. */
export function isApacBrokerManifestWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

