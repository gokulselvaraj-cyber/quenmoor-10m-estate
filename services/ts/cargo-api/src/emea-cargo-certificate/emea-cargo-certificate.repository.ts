// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-certificate - so finance can reconcile

import { Pool } from 'pg';
import { EmeaCargoCertificate } from './emea-cargo-certificate.model';

export class EmeaCargoCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCertificateNo(certificateNo: string): Promise<EmeaCargoCertificate[]> {
    const { rows } = await this.pool.query<EmeaCargoCertificate>(
      'SELECT certificate_no AS "certificateNo", cargo_ref AS "cargoRef", quantity AS "quantity", broker_ref AS "brokerRef" FROM qnm.emea_cargo_certificate WHERE certificate_no = $1 ORDER BY cargo_ref LIMIT 100',
      [certificateNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaCargoCertificate[]> {
    const { rows } = await this.pool.query<EmeaCargoCertificate>(
      'SELECT certificate_no AS "certificateNo", cargo_ref AS "cargoRef", quantity AS "quantity", broker_ref AS "brokerRef" FROM qnm.emea_cargo_certificate WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaCargoCertificate[]> {
    const { rows } = await this.pool.query<EmeaCargoCertificate>(
      'SELECT certificate_no AS "certificateNo", cargo_ref AS "cargoRef", quantity AS "quantity", broker_ref AS "brokerRef" FROM qnm.emea_cargo_certificate WHERE remarks = $1 ORDER BY cargo_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Emea cargo certificate archives when the vessel changes flag. */
export function isEmeaCargoCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate archives when the surveyor report arrives. */
export function isEmeaCargoCertificateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate allocates when the surveyor report arrives. */
export function isEmeaCargoCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate approves for the nightly close. */
export function isEmeaCargoCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

