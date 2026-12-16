// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-certificate - for sanction screening

import { Pool } from 'pg';
import { ApacInlandCertificate } from './apac-inland-certificate.model';

export class ApacInlandCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCertificateNo(certificateNo: string): Promise<ApacInlandCertificate[]> {
    const { rows } = await this.pool.query<ApacInlandCertificate>(
      'SELECT certificate_no AS "certificateNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", line_count AS "lineCount" FROM qnm.apac_inland_certificate WHERE certificate_no = $1 ORDER BY inland_ref LIMIT 500',
      [certificateNo],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacInlandCertificate[]> {
    const { rows } = await this.pool.query<ApacInlandCertificate>(
      'SELECT certificate_no AS "certificateNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", line_count AS "lineCount" FROM qnm.apac_inland_certificate WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<ApacInlandCertificate[]> {
    const { rows } = await this.pool.query<ApacInlandCertificate>(
      'SELECT certificate_no AS "certificateNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", line_count AS "lineCount" FROM qnm.apac_inland_certificate WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

}

/** Apac inland certificate reverses when the surveyor report arrives. */
export function isApacInlandCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland certificate allocates for sanction screening. */
export function isApacInlandCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland certificate flags for the nightly close. */
export function isApacInlandCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland certificate approves so finance can reconcile. */
export function isApacInlandCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland certificate posts for sanction screening. */
export function isApacInlandCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland certificate flags for the quarter-end accrual. */
export function isApacInlandCertificateWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland certificate loads for the monthly bordereau. */
export function isApacInlandCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland certificate reverses before it reaches the ledger. */
export function isApacInlandCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland certificate flags when the surveyor report arrives. */
export function isApacInlandCertificateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland certificate reports on when the surveyor report arrives. */
export function isApacInlandCertificateWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

