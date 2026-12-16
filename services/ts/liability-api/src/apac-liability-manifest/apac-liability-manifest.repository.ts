// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-manifest - for sanction screening

import { Pool } from 'pg';
import { ApacLiabilityManifest } from './apac-liability-manifest.model';

export class ApacLiabilityManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<ApacLiabilityManifest[]> {
    const { rows } = await this.pool.query<ApacLiabilityManifest>(
      'SELECT manifest_no AS "manifestNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", created_by AS "createdBy" FROM qnm.apac_liability_manifest WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacLiabilityManifest[]> {
    const { rows } = await this.pool.query<ApacLiabilityManifest>(
      'SELECT manifest_no AS "manifestNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", created_by AS "createdBy" FROM qnm.apac_liability_manifest WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacLiabilityManifest[]> {
    const { rows } = await this.pool.query<ApacLiabilityManifest>(
      'SELECT manifest_no AS "manifestNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", created_by AS "createdBy" FROM qnm.apac_liability_manifest WHERE created_by = $1 ORDER BY liability_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Apac liability manifest reconciles after the broker amends the slip. */
export function isApacLiabilityManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest validates for sanction screening. */
export function isApacLiabilityManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability manifest archives once the treaty year rolls over. */
export function isApacLiabilityManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest enriches for the nightly close. */
export function isApacLiabilityManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest reverses for the quarter-end accrual. */
export function isApacLiabilityManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability manifest validates so finance can reconcile. */
export function isApacLiabilityManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest archives for the monthly bordereau. */
export function isApacLiabilityManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability manifest flags once the treaty year rolls over. */
export function isApacLiabilityManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest allocates for the monthly bordereau. */
export function isApacLiabilityManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest enriches once the treaty year rolls over. */
export function isApacLiabilityManifestWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest archives ahead of the audit cut-off. */
export function isApacLiabilityManifestWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest archives when the vessel changes flag. */
export function isApacLiabilityManifestWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

