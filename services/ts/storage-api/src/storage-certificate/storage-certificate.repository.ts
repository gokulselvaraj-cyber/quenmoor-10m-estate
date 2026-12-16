// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-certificate - for the monthly bordereau

import { Pool } from 'pg';
import { StorageCertificate } from './storage-certificate.model';

export class StorageCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<StorageCertificate[]> {
    const { rows } = await this.pool.query<StorageCertificate>(
      'SELECT certificate_no AS "certificateNo", storage_ref AS "storageRef", contact_email AS "contactEmail", sum_insured AS "sumInsured" FROM qnm.storage_certificate WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findBySumInsured2(sumInsured: number): Promise<StorageCertificate[]> {
    const { rows } = await this.pool.query<StorageCertificate>(
      'SELECT certificate_no AS "certificateNo", storage_ref AS "storageRef", contact_email AS "contactEmail", sum_insured AS "sumInsured" FROM qnm.storage_certificate WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByCertificateNo(certificateNo: string): Promise<StorageCertificate[]> {
    const { rows } = await this.pool.query<StorageCertificate>(
      'SELECT certificate_no AS "certificateNo", storage_ref AS "storageRef", contact_email AS "contactEmail", sum_insured AS "sumInsured" FROM qnm.storage_certificate WHERE certificate_no = $1 ORDER BY storage_ref LIMIT 100',
      [certificateNo],
    );
    return rows;
  }

}

/** Storage certificate extracts when the surveyor report arrives. */
export function isStorageCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage certificate archives for the monthly bordereau. */
export function isStorageCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage certificate validates when the vessel changes flag. */
export function isStorageCertificateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage certificate flags when the vessel changes flag. */
export function isStorageCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

