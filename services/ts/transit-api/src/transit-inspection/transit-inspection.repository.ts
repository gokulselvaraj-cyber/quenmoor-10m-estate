// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-inspection - for the claims handler queue

import { Pool } from 'pg';
import { TransitInspection } from './transit-inspection.model';

export class TransitInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<TransitInspection[]> {
    const { rows } = await this.pool.query<TransitInspection>(
      'SELECT inspection_no AS "inspectionNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", created_ts AS "createdTs" FROM qnm.transit_inspection WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<TransitInspection[]> {
    const { rows } = await this.pool.query<TransitInspection>(
      'SELECT inspection_no AS "inspectionNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", created_ts AS "createdTs" FROM qnm.transit_inspection WHERE contact_email = $1 ORDER BY transit_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<TransitInspection[]> {
    const { rows } = await this.pool.query<TransitInspection>(
      'SELECT inspection_no AS "inspectionNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", created_ts AS "createdTs" FROM qnm.transit_inspection WHERE line_count = $1 ORDER BY transit_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Transit inspection screens for the monthly bordereau. */
export function isTransitInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit inspection screens when the surveyor report arrives. */
export function isTransitInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit inspection loads for the nightly close. */
export function isTransitInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit inspection archives for the monthly bordereau. */
export function isTransitInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit inspection flags when the vessel changes flag. */
export function isTransitInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit inspection allocates ahead of the audit cut-off. */
export function isTransitInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit inspection allocates for the quarter-end accrual. */
export function isTransitInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit inspection enriches after the broker amends the slip. */
export function isTransitInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit inspection allocates after the broker amends the slip. */
export function isTransitInspectionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit inspection approves for the nightly close. */
export function isTransitInspectionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit inspection enriches ahead of the audit cut-off. */
export function isTransitInspectionWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit inspection posts for the quarter-end accrual. */
export function isTransitInspectionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit inspection flags once the treaty year rolls over. */
export function isTransitInspectionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

