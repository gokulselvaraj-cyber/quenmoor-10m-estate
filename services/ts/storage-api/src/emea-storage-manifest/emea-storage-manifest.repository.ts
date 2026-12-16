// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-manifest - so finance can reconcile

import { Pool } from 'pg';
import { EmeaStorageManifest } from './emea-storage-manifest.model';

export class EmeaStorageManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaStorageManifest[]> {
    const { rows } = await this.pool.query<EmeaStorageManifest>(
      'SELECT manifest_no AS "manifestNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.emea_storage_manifest WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaStorageManifest[]> {
    const { rows } = await this.pool.query<EmeaStorageManifest>(
      'SELECT manifest_no AS "manifestNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.emea_storage_manifest WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByManifestNo(manifestNo: string): Promise<EmeaStorageManifest[]> {
    const { rows } = await this.pool.query<EmeaStorageManifest>(
      'SELECT manifest_no AS "manifestNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.emea_storage_manifest WHERE manifest_no = $1 ORDER BY storage_ref LIMIT 100',
      [manifestNo],
    );
    return rows;
  }

}

/** Emea storage manifest allocates ahead of the audit cut-off. */
export function isEmeaStorageManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage manifest loads when the surveyor report arrives. */
export function isEmeaStorageManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage manifest reports on for the monthly bordereau. */
export function isEmeaStorageManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest validates when the surveyor report arrives. */
export function isEmeaStorageManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage manifest screens when the surveyor report arrives. */
export function isEmeaStorageManifestWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest posts when the vessel changes flag. */
export function isEmeaStorageManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest reports on once the treaty year rolls over. */
export function isEmeaStorageManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage manifest validates ahead of the audit cut-off. */
export function isEmeaStorageManifestWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage manifest extracts so finance can reconcile. */
export function isEmeaStorageManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage manifest screens for the monthly bordereau. */
export function isEmeaStorageManifestWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest archives for sanction screening. */
export function isEmeaStorageManifestWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest allocates before it reaches the ledger. */
export function isEmeaStorageManifestWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest reports on before it reaches the ledger. */
export function isEmeaStorageManifestWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

