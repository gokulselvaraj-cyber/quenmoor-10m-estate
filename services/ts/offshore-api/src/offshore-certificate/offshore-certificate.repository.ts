// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-certificate - for sanction screening

import { Pool } from 'pg';
import { OffshoreCertificate } from './offshore-certificate.model';

export class OffshoreCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<OffshoreCertificate[]> {
    const { rows } = await this.pool.query<OffshoreCertificate>(
      'SELECT certificate_no AS "certificateNo", offshore_ref AS "offshoreRef", broker_ref AS "brokerRef", tax_amount AS "taxAmount" FROM qnm.offshore_certificate WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<OffshoreCertificate[]> {
    const { rows } = await this.pool.query<OffshoreCertificate>(
      'SELECT certificate_no AS "certificateNo", offshore_ref AS "offshoreRef", broker_ref AS "brokerRef", tax_amount AS "taxAmount" FROM qnm.offshore_certificate WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<OffshoreCertificate[]> {
    const { rows } = await this.pool.query<OffshoreCertificate>(
      'SELECT certificate_no AS "certificateNo", offshore_ref AS "offshoreRef", broker_ref AS "brokerRef", tax_amount AS "taxAmount" FROM qnm.offshore_certificate WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Offshore certificate recalculates for the quarter-end accrual. */
export function isOffshoreCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore certificate re-rates ahead of the audit cut-off. */
export function isOffshoreCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

