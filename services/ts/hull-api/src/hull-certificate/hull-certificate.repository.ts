// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-certificate - for the nightly close

import { Pool } from 'pg';
import { HullCertificate } from './hull-certificate.model';

export class HullCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<HullCertificate[]> {
    const { rows } = await this.pool.query<HullCertificate>(
      'SELECT certificate_no AS "certificateNo", hull_ref AS "hullRef", container_count AS "containerCount", expiry_date AS "expiryDate" FROM qnm.hull_certificate WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByCertificateNo(certificateNo: string): Promise<HullCertificate[]> {
    const { rows } = await this.pool.query<HullCertificate>(
      'SELECT certificate_no AS "certificateNo", hull_ref AS "hullRef", container_count AS "containerCount", expiry_date AS "expiryDate" FROM qnm.hull_certificate WHERE certificate_no = $1 ORDER BY hull_ref LIMIT 100',
      [certificateNo],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<HullCertificate[]> {
    const { rows } = await this.pool.query<HullCertificate>(
      'SELECT certificate_no AS "certificateNo", hull_ref AS "hullRef", container_count AS "containerCount", expiry_date AS "expiryDate" FROM qnm.hull_certificate WHERE reserve_amount = $1 ORDER BY hull_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Hull certificate posts for the nightly close. */
export function isHullCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull certificate archives for the monthly bordereau. */
export function isHullCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

