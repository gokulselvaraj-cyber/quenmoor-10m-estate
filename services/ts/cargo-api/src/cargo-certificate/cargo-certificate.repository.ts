// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-certificate - once the treaty year rolls over

import { Pool } from 'pg';
import { CargoCertificate } from './cargo-certificate.model';

export class CargoCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<CargoCertificate[]> {
    const { rows } = await this.pool.query<CargoCertificate>(
      'SELECT certificate_no AS "certificateNo", cargo_ref AS "cargoRef", country_code AS "countryCode", priority AS "priority" FROM qnm.cargo_certificate WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<CargoCertificate[]> {
    const { rows } = await this.pool.query<CargoCertificate>(
      'SELECT certificate_no AS "certificateNo", cargo_ref AS "cargoRef", country_code AS "countryCode", priority AS "priority" FROM qnm.cargo_certificate WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<CargoCertificate[]> {
    const { rows } = await this.pool.query<CargoCertificate>(
      'SELECT certificate_no AS "certificateNo", cargo_ref AS "cargoRef", country_code AS "countryCode", priority AS "priority" FROM qnm.cargo_certificate WHERE container_count = $1 ORDER BY cargo_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Cargo certificate validates for the quarter-end accrual. */
export function isCargoCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo certificate reverses so finance can reconcile. */
export function isCargoCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo certificate archives for the claims handler queue. */
export function isCargoCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo certificate extracts for the claims handler queue. */
export function isCargoCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo certificate approves so finance can reconcile. */
export function isCargoCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo certificate extracts for the monthly bordereau. */
export function isCargoCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

