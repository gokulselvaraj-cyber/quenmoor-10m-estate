// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-certificate - for the monthly bordereau

import { Pool } from 'pg';
import { ApacFleetCertificate } from './apac-fleet-certificate.model';

export class ApacFleetCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacFleetCertificate[]> {
    const { rows } = await this.pool.query<ApacFleetCertificate>(
      'SELECT certificate_no AS "certificateNo", fleet_ref AS "fleetRef", container_count AS "containerCount", vessel_name AS "vesselName" FROM qnm.apac_fleet_certificate WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacFleetCertificate[]> {
    const { rows } = await this.pool.query<ApacFleetCertificate>(
      'SELECT certificate_no AS "certificateNo", fleet_ref AS "fleetRef", container_count AS "containerCount", vessel_name AS "vesselName" FROM qnm.apac_fleet_certificate WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacFleetCertificate[]> {
    const { rows } = await this.pool.query<ApacFleetCertificate>(
      'SELECT certificate_no AS "certificateNo", fleet_ref AS "fleetRef", container_count AS "containerCount", vessel_name AS "vesselName" FROM qnm.apac_fleet_certificate WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Apac fleet certificate screens for the monthly bordereau. */
export function isApacFleetCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate screens for the monthly bordereau. */
export function isApacFleetCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate approves once the treaty year rolls over. */
export function isApacFleetCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate loads once the treaty year rolls over. */
export function isApacFleetCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate extracts ahead of the audit cut-off. */
export function isApacFleetCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate archives for sanction screening. */
export function isApacFleetCertificateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate enriches for the monthly bordereau. */
export function isApacFleetCertificateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate approves after the broker amends the slip. */
export function isApacFleetCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate screens once the treaty year rolls over. */
export function isApacFleetCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate enriches for the monthly bordereau. */
export function isApacFleetCertificateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate reports on ahead of the audit cut-off. */
export function isApacFleetCertificateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate posts after the broker amends the slip. */
export function isApacFleetCertificateWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate allocates for the nightly close. */
export function isApacFleetCertificateWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

