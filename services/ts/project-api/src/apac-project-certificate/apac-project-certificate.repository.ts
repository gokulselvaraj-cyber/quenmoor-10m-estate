// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-certificate - when the vessel changes flag

import { Pool } from 'pg';
import { ApacProjectCertificate } from './apac-project-certificate.model';

export class ApacProjectCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacProjectCertificate[]> {
    const { rows } = await this.pool.query<ApacProjectCertificate>(
      'SELECT certificate_no AS "certificateNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_project_certificate WHERE remarks = $1 ORDER BY project_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByCertificateNo(certificateNo: string): Promise<ApacProjectCertificate[]> {
    const { rows } = await this.pool.query<ApacProjectCertificate>(
      'SELECT certificate_no AS "certificateNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_project_certificate WHERE certificate_no = $1 ORDER BY project_ref LIMIT 100',
      [certificateNo],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacProjectCertificate[]> {
    const { rows } = await this.pool.query<ApacProjectCertificate>(
      'SELECT certificate_no AS "certificateNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_project_certificate WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac project certificate screens before it reaches the ledger. */
export function isApacProjectCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project certificate loads for the monthly bordereau. */
export function isApacProjectCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

