// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-certificate - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaReinsuranceCertificate } from './emea-reinsurance-certificate.model';

export class EmeaReinsuranceCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsuranceCertificate[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCertificate>(
      'SELECT certificate_no AS "certificateNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.emea_reinsurance_certificate WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaReinsuranceCertificate[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCertificate>(
      'SELECT certificate_no AS "certificateNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.emea_reinsurance_certificate WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaReinsuranceCertificate[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCertificate>(
      'SELECT certificate_no AS "certificateNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.emea_reinsurance_certificate WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea reinsurance certificate loads for the quarter-end accrual. */
export function isEmeaReinsuranceCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate validates once the treaty year rolls over. */
export function isEmeaReinsuranceCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

