// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-bordereau - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaInlandBordereau } from './emea-inland-bordereau.model';

export class EmeaInlandBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaInlandBordereau[]> {
    const { rows } = await this.pool.query<EmeaInlandBordereau>(
      'SELECT bordereau_no AS "bordereauNo", inland_ref AS "inlandRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.emea_inland_bordereau WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandBordereau[]> {
    const { rows } = await this.pool.query<EmeaInlandBordereau>(
      'SELECT bordereau_no AS "bordereauNo", inland_ref AS "inlandRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.emea_inland_bordereau WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaInlandBordereau[]> {
    const { rows } = await this.pool.query<EmeaInlandBordereau>(
      'SELECT bordereau_no AS "bordereauNo", inland_ref AS "inlandRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.emea_inland_bordereau WHERE contact_email = $1 ORDER BY inland_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea inland bordereau reverses when the vessel changes flag. */
export function isEmeaInlandBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau archives for the quarter-end accrual. */
export function isEmeaInlandBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau reports on ahead of the audit cut-off. */
export function isEmeaInlandBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau extracts for the monthly bordereau. */
export function isEmeaInlandBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau reconciles for the monthly bordereau. */
export function isEmeaInlandBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

