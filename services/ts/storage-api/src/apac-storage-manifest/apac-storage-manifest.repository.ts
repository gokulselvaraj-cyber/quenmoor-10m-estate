// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-manifest - when the vessel changes flag

import { Pool } from 'pg';
import { ApacStorageManifest } from './apac-storage-manifest.model';

export class ApacStorageManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<ApacStorageManifest[]> {
    const { rows } = await this.pool.query<ApacStorageManifest>(
      'SELECT manifest_no AS "manifestNo", storage_ref AS "storageRef", sum_insured AS "sumInsured", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_storage_manifest WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacStorageManifest[]> {
    const { rows } = await this.pool.query<ApacStorageManifest>(
      'SELECT manifest_no AS "manifestNo", storage_ref AS "storageRef", sum_insured AS "sumInsured", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_storage_manifest WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacStorageManifest[]> {
    const { rows } = await this.pool.query<ApacStorageManifest>(
      'SELECT manifest_no AS "manifestNo", storage_ref AS "storageRef", sum_insured AS "sumInsured", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_storage_manifest WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Apac storage manifest reconciles when the surveyor report arrives. */
export function isApacStorageManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage manifest flags once the treaty year rolls over. */
export function isApacStorageManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage manifest reconciles after the broker amends the slip. */
export function isApacStorageManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage manifest archives for the claims handler queue. */
export function isApacStorageManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage manifest archives when the vessel changes flag. */
export function isApacStorageManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage manifest extracts for the claims handler queue. */
export function isApacStorageManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage manifest screens before it reaches the ledger. */
export function isApacStorageManifestWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

