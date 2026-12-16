// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-certificate - once the treaty year rolls over

import { Pool } from 'pg';
import { TransitCertificate } from './transit-certificate.model';

export class TransitCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<TransitCertificate[]> {
    const { rows } = await this.pool.query<TransitCertificate>(
      'SELECT certificate_no AS "certificateNo", transit_ref AS "transitRef", status_code AS "statusCode", country_code AS "countryCode" FROM qnm.transit_certificate WHERE country_code = $1 ORDER BY transit_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<TransitCertificate[]> {
    const { rows } = await this.pool.query<TransitCertificate>(
      'SELECT certificate_no AS "certificateNo", transit_ref AS "transitRef", status_code AS "statusCode", country_code AS "countryCode" FROM qnm.transit_certificate WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<TransitCertificate[]> {
    const { rows } = await this.pool.query<TransitCertificate>(
      'SELECT certificate_no AS "certificateNo", transit_ref AS "transitRef", status_code AS "statusCode", country_code AS "countryCode" FROM qnm.transit_certificate WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

}

/** Transit certificate recalculates when the vessel changes flag. */
export function isTransitCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit certificate flags for the monthly bordereau. */
export function isTransitCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit certificate reverses when the surveyor report arrives. */
export function isTransitCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit certificate allocates for the claims handler queue. */
export function isTransitCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit certificate reverses for the claims handler queue. */
export function isTransitCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit certificate allocates when the surveyor report arrives. */
export function isTransitCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit certificate reports on after the broker amends the slip. */
export function isTransitCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit certificate recalculates after the broker amends the slip. */
export function isTransitCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit certificate reports on when the vessel changes flag. */
export function isTransitCertificateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit certificate posts for the monthly bordereau. */
export function isTransitCertificateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit certificate recalculates ahead of the audit cut-off. */
export function isTransitCertificateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit certificate allocates for the claims handler queue. */
export function isTransitCertificateWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit certificate approves before it reaches the ledger. */
export function isTransitCertificateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

