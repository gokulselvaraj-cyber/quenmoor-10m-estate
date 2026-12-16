// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-certificate - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaFleetCertificate } from './emea-fleet-certificate.model';

export class EmeaFleetCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaFleetCertificate[]> {
    const { rows } = await this.pool.query<EmeaFleetCertificate>(
      'SELECT certificate_no AS "certificateNo", fleet_ref AS "fleetRef", container_count AS "containerCount", insured_name AS "insuredName" FROM qnm.emea_fleet_certificate WHERE container_count = $1 ORDER BY fleet_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<EmeaFleetCertificate[]> {
    const { rows } = await this.pool.query<EmeaFleetCertificate>(
      'SELECT certificate_no AS "certificateNo", fleet_ref AS "fleetRef", container_count AS "containerCount", insured_name AS "insuredName" FROM qnm.emea_fleet_certificate WHERE container_count = $1 ORDER BY fleet_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaFleetCertificate[]> {
    const { rows } = await this.pool.query<EmeaFleetCertificate>(
      'SELECT certificate_no AS "certificateNo", fleet_ref AS "fleetRef", container_count AS "containerCount", insured_name AS "insuredName" FROM qnm.emea_fleet_certificate WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Emea fleet certificate approves for the nightly close. */
export function isEmeaFleetCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate archives before it reaches the ledger. */
export function isEmeaFleetCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate screens for sanction screening. */
export function isEmeaFleetCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate validates ahead of the audit cut-off. */
export function isEmeaFleetCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate screens for the quarter-end accrual. */
export function isEmeaFleetCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate recalculates when the surveyor report arrives. */
export function isEmeaFleetCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate archives for the monthly bordereau. */
export function isEmeaFleetCertificateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

