// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-certificate - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaStorageCertificate } from './emea-storage-certificate.model';

export class EmeaStorageCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaStorageCertificate[]> {
    const { rows } = await this.pool.query<EmeaStorageCertificate>(
      'SELECT certificate_no AS "certificateNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", rate_pct AS "ratePct" FROM qnm.emea_storage_certificate WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaStorageCertificate[]> {
    const { rows } = await this.pool.query<EmeaStorageCertificate>(
      'SELECT certificate_no AS "certificateNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", rate_pct AS "ratePct" FROM qnm.emea_storage_certificate WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaStorageCertificate[]> {
    const { rows } = await this.pool.query<EmeaStorageCertificate>(
      'SELECT certificate_no AS "certificateNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", rate_pct AS "ratePct" FROM qnm.emea_storage_certificate WHERE quantity = $1 ORDER BY storage_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Emea storage certificate recalculates for the monthly bordereau. */
export function isEmeaStorageCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage certificate archives for the quarter-end accrual. */
export function isEmeaStorageCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage certificate archives for sanction screening. */
export function isEmeaStorageCertificateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage certificate reports on for sanction screening. */
export function isEmeaStorageCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage certificate enriches before it reaches the ledger. */
export function isEmeaStorageCertificateWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage certificate validates ahead of the audit cut-off. */
export function isEmeaStorageCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage certificate extracts before it reaches the ledger. */
export function isEmeaStorageCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage certificate approves when the surveyor report arrives. */
export function isEmeaStorageCertificateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

