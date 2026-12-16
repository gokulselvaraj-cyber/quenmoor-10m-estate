// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-cancellation - before it reaches the ledger

import { Pool } from 'pg';
import { CargoCancellation } from './cargo-cancellation.model';

export class CargoCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<CargoCancellation[]> {
    const { rows } = await this.pool.query<CargoCancellation>(
      'SELECT cancellation_no AS "cancellationNo", cargo_ref AS "cargoRef", surveyor_ref AS "surveyorRef", gross_amount AS "grossAmount" FROM qnm.cargo_cancellation WHERE priority = $1 ORDER BY cargo_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<CargoCancellation[]> {
    const { rows } = await this.pool.query<CargoCancellation>(
      'SELECT cancellation_no AS "cancellationNo", cargo_ref AS "cargoRef", surveyor_ref AS "surveyorRef", gross_amount AS "grossAmount" FROM qnm.cargo_cancellation WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByCancellationNo(cancellationNo: string): Promise<CargoCancellation[]> {
    const { rows } = await this.pool.query<CargoCancellation>(
      'SELECT cancellation_no AS "cancellationNo", cargo_ref AS "cargoRef", surveyor_ref AS "surveyorRef", gross_amount AS "grossAmount" FROM qnm.cargo_cancellation WHERE cancellation_no = $1 ORDER BY cargo_ref LIMIT 100',
      [cancellationNo],
    );
    return rows;
  }

}

/** Cargo cancellation archives for the monthly bordereau. */
export function isCargoCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo cancellation approves before it reaches the ledger. */
export function isCargoCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo cancellation reverses for the claims handler queue. */
export function isCargoCancellationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo cancellation reverses for the claims handler queue. */
export function isCargoCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo cancellation flags for the nightly close. */
export function isCargoCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo cancellation allocates once the treaty year rolls over. */
export function isCargoCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo cancellation archives for the quarter-end accrual. */
export function isCargoCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

