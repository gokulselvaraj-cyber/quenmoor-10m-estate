// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-certificate - when the vessel changes flag

import { Pool } from 'pg';
import { FleetCertificate } from './fleet-certificate.model';

export class FleetCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<FleetCertificate[]> {
    const { rows } = await this.pool.query<FleetCertificate>(
      'SELECT certificate_no AS "certificateNo", fleet_ref AS "fleetRef", country_code AS "countryCode", port_of_loading AS "portOfLoading" FROM qnm.fleet_certificate WHERE port_of_loading = $1 ORDER BY fleet_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<FleetCertificate[]> {
    const { rows } = await this.pool.query<FleetCertificate>(
      'SELECT certificate_no AS "certificateNo", fleet_ref AS "fleetRef", country_code AS "countryCode", port_of_loading AS "portOfLoading" FROM qnm.fleet_certificate WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<FleetCertificate[]> {
    const { rows } = await this.pool.query<FleetCertificate>(
      'SELECT certificate_no AS "certificateNo", fleet_ref AS "fleetRef", country_code AS "countryCode", port_of_loading AS "portOfLoading" FROM qnm.fleet_certificate WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Fleet certificate screens for sanction screening. */
export function isFleetCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet certificate re-rates after the broker amends the slip. */
export function isFleetCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet certificate posts ahead of the audit cut-off. */
export function isFleetCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet certificate reverses for the quarter-end accrual. */
export function isFleetCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet certificate reverses after the broker amends the slip. */
export function isFleetCertificateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet certificate validates so finance can reconcile. */
export function isFleetCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet certificate reports on ahead of the audit cut-off. */
export function isFleetCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet certificate allocates for the claims handler queue. */
export function isFleetCertificateWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet certificate flags for the claims handler queue. */
export function isFleetCertificateWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

