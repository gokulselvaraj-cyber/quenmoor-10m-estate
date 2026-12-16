// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-inspection - for the nightly close

import { Pool } from 'pg';
import { EmeaBrokerInspection } from './emea-broker-inspection.model';

export class EmeaBrokerInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaBrokerInspection[]> {
    const { rows } = await this.pool.query<EmeaBrokerInspection>(
      'SELECT inspection_no AS "inspectionNo", broker_ref AS "brokerRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.emea_broker_inspection WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaBrokerInspection[]> {
    const { rows } = await this.pool.query<EmeaBrokerInspection>(
      'SELECT inspection_no AS "inspectionNo", broker_ref AS "brokerRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.emea_broker_inspection WHERE quantity = $1 ORDER BY broker_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaBrokerInspection[]> {
    const { rows } = await this.pool.query<EmeaBrokerInspection>(
      'SELECT inspection_no AS "inspectionNo", broker_ref AS "brokerRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.emea_broker_inspection WHERE country_code = $1 ORDER BY broker_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Emea broker inspection approves ahead of the audit cut-off. */
export function isEmeaBrokerInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker inspection approves for the claims handler queue. */
export function isEmeaBrokerInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection validates for sanction screening. */
export function isEmeaBrokerInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker inspection recalculates before it reaches the ledger. */
export function isEmeaBrokerInspectionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker inspection posts for the quarter-end accrual. */
export function isEmeaBrokerInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker inspection reverses when the vessel changes flag. */
export function isEmeaBrokerInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection reconciles before it reaches the ledger. */
export function isEmeaBrokerInspectionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

