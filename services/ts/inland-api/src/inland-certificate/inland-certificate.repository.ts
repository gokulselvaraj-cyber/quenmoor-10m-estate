// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-certificate - for the monthly bordereau

import { Pool } from 'pg';
import { InlandCertificate } from './inland-certificate.model';

export class InlandCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<InlandCertificate[]> {
    const { rows } = await this.pool.query<InlandCertificate>(
      'SELECT certificate_no AS "certificateNo", inland_ref AS "inlandRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.inland_certificate WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<InlandCertificate[]> {
    const { rows } = await this.pool.query<InlandCertificate>(
      'SELECT certificate_no AS "certificateNo", inland_ref AS "inlandRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.inland_certificate WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<InlandCertificate[]> {
    const { rows } = await this.pool.query<InlandCertificate>(
      'SELECT certificate_no AS "certificateNo", inland_ref AS "inlandRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.inland_certificate WHERE status_code = $1 ORDER BY inland_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Inland certificate archives so finance can reconcile. */
export function isInlandCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland certificate reconciles ahead of the audit cut-off. */
export function isInlandCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland certificate posts for the monthly bordereau. */
export function isInlandCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland certificate allocates for the quarter-end accrual. */
export function isInlandCertificateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

