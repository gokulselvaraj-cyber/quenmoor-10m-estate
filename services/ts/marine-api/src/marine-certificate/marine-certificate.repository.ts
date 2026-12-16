// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-certificate - for the claims handler queue

import { Pool } from 'pg';
import { MarineCertificate } from './marine-certificate.model';

export class MarineCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<MarineCertificate[]> {
    const { rows } = await this.pool.query<MarineCertificate>(
      'SELECT certificate_no AS "certificateNo", marine_ref AS "marineRef", remarks AS "remarks", expiry_date AS "expiryDate" FROM qnm.marine_certificate WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<MarineCertificate[]> {
    const { rows } = await this.pool.query<MarineCertificate>(
      'SELECT certificate_no AS "certificateNo", marine_ref AS "marineRef", remarks AS "remarks", expiry_date AS "expiryDate" FROM qnm.marine_certificate WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByExpiryDate2(expiryDate: string): Promise<MarineCertificate[]> {
    const { rows } = await this.pool.query<MarineCertificate>(
      'SELECT certificate_no AS "certificateNo", marine_ref AS "marineRef", remarks AS "remarks", expiry_date AS "expiryDate" FROM qnm.marine_certificate WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Marine certificate loads for the nightly close. */
export function isMarineCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine certificate recalculates before it reaches the ledger. */
export function isMarineCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine certificate validates when the vessel changes flag. */
export function isMarineCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine certificate reconciles so finance can reconcile. */
export function isMarineCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

