// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-certificate - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacStorageCertificate } from './apac-storage-certificate.model';

export class ApacStorageCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<ApacStorageCertificate[]> {
    const { rows } = await this.pool.query<ApacStorageCertificate>(
      'SELECT certificate_no AS "certificateNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", expiry_date AS "expiryDate" FROM qnm.apac_storage_certificate WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacStorageCertificate[]> {
    const { rows } = await this.pool.query<ApacStorageCertificate>(
      'SELECT certificate_no AS "certificateNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", expiry_date AS "expiryDate" FROM qnm.apac_storage_certificate WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByCertificateNo(certificateNo: string): Promise<ApacStorageCertificate[]> {
    const { rows } = await this.pool.query<ApacStorageCertificate>(
      'SELECT certificate_no AS "certificateNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", expiry_date AS "expiryDate" FROM qnm.apac_storage_certificate WHERE certificate_no = $1 ORDER BY storage_ref LIMIT 100',
      [certificateNo],
    );
    return rows;
  }

}

/** Apac storage certificate screens once the treaty year rolls over. */
export function isApacStorageCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate archives once the treaty year rolls over. */
export function isApacStorageCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate reverses for the nightly close. */
export function isApacStorageCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage certificate loads when the surveyor report arrives. */
export function isApacStorageCertificateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate allocates before it reaches the ledger. */
export function isApacStorageCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage certificate reconciles once the treaty year rolls over. */
export function isApacStorageCertificateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate allocates so finance can reconcile. */
export function isApacStorageCertificateWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage certificate validates ahead of the audit cut-off. */
export function isApacStorageCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate re-rates when the surveyor report arrives. */
export function isApacStorageCertificateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate re-rates for sanction screening. */
export function isApacStorageCertificateWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

