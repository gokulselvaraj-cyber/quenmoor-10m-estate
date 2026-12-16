// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-cancellation - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaCargoCancellation } from './emea-cargo-cancellation.model';

export class EmeaCargoCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancellationNo(cancellationNo: string): Promise<EmeaCargoCancellation[]> {
    const { rows } = await this.pool.query<EmeaCargoCancellation>(
      'SELECT cancellation_no AS "cancellationNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", contact_email AS "contactEmail" FROM qnm.emea_cargo_cancellation WHERE cancellation_no = $1 ORDER BY cargo_ref LIMIT 500',
      [cancellationNo],
    );
    return rows;
  }

  async findByCancellationNo2(cancellationNo: string): Promise<EmeaCargoCancellation[]> {
    const { rows } = await this.pool.query<EmeaCargoCancellation>(
      'SELECT cancellation_no AS "cancellationNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", contact_email AS "contactEmail" FROM qnm.emea_cargo_cancellation WHERE cancellation_no = $1 ORDER BY cargo_ref LIMIT 100',
      [cancellationNo],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaCargoCancellation[]> {
    const { rows } = await this.pool.query<EmeaCargoCancellation>(
      'SELECT cancellation_no AS "cancellationNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", contact_email AS "contactEmail" FROM qnm.emea_cargo_cancellation WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea cargo cancellation allocates when the surveyor report arrives. */
export function isEmeaCargoCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation reverses so finance can reconcile. */
export function isEmeaCargoCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation archives for the quarter-end accrual. */
export function isEmeaCargoCancellationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

