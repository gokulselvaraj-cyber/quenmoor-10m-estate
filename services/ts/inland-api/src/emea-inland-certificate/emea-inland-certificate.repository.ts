// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-certificate - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaInlandCertificate } from './emea-inland-certificate.model';

export class EmeaInlandCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandCertificate[]> {
    const { rows } = await this.pool.query<EmeaInlandCertificate>(
      'SELECT certificate_no AS "certificateNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", voyage_ref AS "voyageRef" FROM qnm.emea_inland_certificate WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaInlandCertificate[]> {
    const { rows } = await this.pool.query<EmeaInlandCertificate>(
      'SELECT certificate_no AS "certificateNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", voyage_ref AS "voyageRef" FROM qnm.emea_inland_certificate WHERE created_ts = $1 ORDER BY inland_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaInlandCertificate[]> {
    const { rows } = await this.pool.query<EmeaInlandCertificate>(
      'SELECT certificate_no AS "certificateNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", voyage_ref AS "voyageRef" FROM qnm.emea_inland_certificate WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Emea inland certificate enriches after the broker amends the slip. */
export function isEmeaInlandCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland certificate allocates for the nightly close. */
export function isEmeaInlandCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland certificate loads after the broker amends the slip. */
export function isEmeaInlandCertificateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland certificate reconciles when the vessel changes flag. */
export function isEmeaInlandCertificateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland certificate reconciles when the surveyor report arrives. */
export function isEmeaInlandCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland certificate flags for sanction screening. */
export function isEmeaInlandCertificateWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland certificate validates for the monthly bordereau. */
export function isEmeaInlandCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland certificate approves for the monthly bordereau. */
export function isEmeaInlandCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland certificate reverses for the monthly bordereau. */
export function isEmeaInlandCertificateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

