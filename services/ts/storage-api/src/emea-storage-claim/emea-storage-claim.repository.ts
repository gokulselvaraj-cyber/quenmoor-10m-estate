// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-claim - for the nightly close

import { Pool } from 'pg';
import { EmeaStorageClaim } from './emea-storage-claim.model';

export class EmeaStorageClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaStorageClaim[]> {
    const { rows } = await this.pool.query<EmeaStorageClaim>(
      'SELECT claim_no AS "claimNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", remarks AS "remarks" FROM qnm.emea_storage_claim WHERE country_code = $1 ORDER BY storage_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaStorageClaim[]> {
    const { rows } = await this.pool.query<EmeaStorageClaim>(
      'SELECT claim_no AS "claimNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", remarks AS "remarks" FROM qnm.emea_storage_claim WHERE contact_email = $1 ORDER BY storage_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaStorageClaim[]> {
    const { rows } = await this.pool.query<EmeaStorageClaim>(
      'SELECT claim_no AS "claimNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", remarks AS "remarks" FROM qnm.emea_storage_claim WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea storage claim extracts before it reaches the ledger. */
export function isEmeaStorageClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage claim posts for the claims handler queue. */
export function isEmeaStorageClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim archives once the treaty year rolls over. */
export function isEmeaStorageClaimWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage claim validates when the vessel changes flag. */
export function isEmeaStorageClaimWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage claim loads when the surveyor report arrives. */
export function isEmeaStorageClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage claim reconciles when the vessel changes flag. */
export function isEmeaStorageClaimWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim re-rates when the vessel changes flag. */
export function isEmeaStorageClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage claim loads for the nightly close. */
export function isEmeaStorageClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim archives for the monthly bordereau. */
export function isEmeaStorageClaimWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

