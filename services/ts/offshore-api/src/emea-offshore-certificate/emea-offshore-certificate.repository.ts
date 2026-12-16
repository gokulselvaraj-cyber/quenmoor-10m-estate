// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-certificate - for the claims handler queue

import { Pool } from 'pg';
import { EmeaOffshoreCertificate } from './emea-offshore-certificate.model';

export class EmeaOffshoreCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaOffshoreCertificate[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCertificate>(
      'SELECT certificate_no AS "certificateNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.emea_offshore_certificate WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCertificateNo(certificateNo: string): Promise<EmeaOffshoreCertificate[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCertificate>(
      'SELECT certificate_no AS "certificateNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.emea_offshore_certificate WHERE certificate_no = $1 ORDER BY offshore_ref LIMIT 100',
      [certificateNo],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaOffshoreCertificate[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCertificate>(
      'SELECT certificate_no AS "certificateNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.emea_offshore_certificate WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea offshore certificate validates after the broker amends the slip. */
export function isEmeaOffshoreCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate screens so finance can reconcile. */
export function isEmeaOffshoreCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate reports on when the surveyor report arrives. */
export function isEmeaOffshoreCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate reconciles before it reaches the ledger. */
export function isEmeaOffshoreCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate reconciles for the quarter-end accrual. */
export function isEmeaOffshoreCertificateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate reports on ahead of the audit cut-off. */
export function isEmeaOffshoreCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate enriches before it reaches the ledger. */
export function isEmeaOffshoreCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate extracts for sanction screening. */
export function isEmeaOffshoreCertificateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate screens before it reaches the ledger. */
export function isEmeaOffshoreCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate validates for the monthly bordereau. */
export function isEmeaOffshoreCertificateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate posts ahead of the audit cut-off. */
export function isEmeaOffshoreCertificateWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate screens after the broker amends the slip. */
export function isEmeaOffshoreCertificateWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate loads for the monthly bordereau. */
export function isEmeaOffshoreCertificateWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

