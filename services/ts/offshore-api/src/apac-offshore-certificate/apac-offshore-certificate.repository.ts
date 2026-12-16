// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-certificate - so finance can reconcile

import { Pool } from 'pg';
import { ApacOffshoreCertificate } from './apac-offshore-certificate.model';

export class ApacOffshoreCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<ApacOffshoreCertificate[]> {
    const { rows } = await this.pool.query<ApacOffshoreCertificate>(
      'SELECT certificate_no AS "certificateNo", offshore_ref AS "offshoreRef", remarks AS "remarks", settlement_date AS "settlementDate" FROM qnm.apac_offshore_certificate WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacOffshoreCertificate[]> {
    const { rows } = await this.pool.query<ApacOffshoreCertificate>(
      'SELECT certificate_no AS "certificateNo", offshore_ref AS "offshoreRef", remarks AS "remarks", settlement_date AS "settlementDate" FROM qnm.apac_offshore_certificate WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByCertificateNo(certificateNo: string): Promise<ApacOffshoreCertificate[]> {
    const { rows } = await this.pool.query<ApacOffshoreCertificate>(
      'SELECT certificate_no AS "certificateNo", offshore_ref AS "offshoreRef", remarks AS "remarks", settlement_date AS "settlementDate" FROM qnm.apac_offshore_certificate WHERE certificate_no = $1 ORDER BY offshore_ref LIMIT 100',
      [certificateNo],
    );
    return rows;
  }

}

/** Apac offshore certificate extracts ahead of the audit cut-off. */
export function isApacOffshoreCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate reverses when the surveyor report arrives. */
export function isApacOffshoreCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

