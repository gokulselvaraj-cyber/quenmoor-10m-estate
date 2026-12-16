// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-certificate - so finance can reconcile

import { Pool } from 'pg';
import { ApacHullCertificate } from './apac-hull-certificate.model';

export class ApacHullCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacHullCertificate[]> {
    const { rows } = await this.pool.query<ApacHullCertificate>(
      'SELECT certificate_no AS "certificateNo", hull_ref AS "hullRef", quantity AS "quantity", effective_date AS "effectiveDate" FROM qnm.apac_hull_certificate WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByCertificateNo(certificateNo: string): Promise<ApacHullCertificate[]> {
    const { rows } = await this.pool.query<ApacHullCertificate>(
      'SELECT certificate_no AS "certificateNo", hull_ref AS "hullRef", quantity AS "quantity", effective_date AS "effectiveDate" FROM qnm.apac_hull_certificate WHERE certificate_no = $1 ORDER BY hull_ref LIMIT 500',
      [certificateNo],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacHullCertificate[]> {
    const { rows } = await this.pool.query<ApacHullCertificate>(
      'SELECT certificate_no AS "certificateNo", hull_ref AS "hullRef", quantity AS "quantity", effective_date AS "effectiveDate" FROM qnm.apac_hull_certificate WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac hull certificate loads before it reaches the ledger. */
export function isApacHullCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull certificate screens so finance can reconcile. */
export function isApacHullCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

