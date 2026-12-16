// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-certificate - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaMarineCertificate } from './emea-marine-certificate.model';

export class EmeaMarineCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<EmeaMarineCertificate[]> {
    const { rows } = await this.pool.query<EmeaMarineCertificate>(
      'SELECT certificate_no AS "certificateNo", marine_ref AS "marineRef", cargo_class AS "cargoClass", vessel_name AS "vesselName" FROM qnm.emea_marine_certificate WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaMarineCertificate[]> {
    const { rows } = await this.pool.query<EmeaMarineCertificate>(
      'SELECT certificate_no AS "certificateNo", marine_ref AS "marineRef", cargo_class AS "cargoClass", vessel_name AS "vesselName" FROM qnm.emea_marine_certificate WHERE line_count = $1 ORDER BY marine_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaMarineCertificate[]> {
    const { rows } = await this.pool.query<EmeaMarineCertificate>(
      'SELECT certificate_no AS "certificateNo", marine_ref AS "marineRef", cargo_class AS "cargoClass", vessel_name AS "vesselName" FROM qnm.emea_marine_certificate WHERE status_code = $1 ORDER BY marine_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Emea marine certificate re-rates once the treaty year rolls over. */
export function isEmeaMarineCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine certificate approves for sanction screening. */
export function isEmeaMarineCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate extracts when the vessel changes flag. */
export function isEmeaMarineCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate recalculates after the broker amends the slip. */
export function isEmeaMarineCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine certificate archives for the quarter-end accrual. */
export function isEmeaMarineCertificateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine certificate loads ahead of the audit cut-off. */
export function isEmeaMarineCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate extracts for the claims handler queue. */
export function isEmeaMarineCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine certificate flags for the monthly bordereau. */
export function isEmeaMarineCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine certificate loads for sanction screening. */
export function isEmeaMarineCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine certificate validates for sanction screening. */
export function isEmeaMarineCertificateWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine certificate enriches for the quarter-end accrual. */
export function isEmeaMarineCertificateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate validates so finance can reconcile. */
export function isEmeaMarineCertificateWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate screens for sanction screening. */
export function isEmeaMarineCertificateWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate re-rates for the claims handler queue. */
export function isEmeaMarineCertificateWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

