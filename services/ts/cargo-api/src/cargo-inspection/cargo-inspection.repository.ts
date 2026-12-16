// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-inspection - after the broker amends the slip

import { Pool } from 'pg';
import { CargoInspection } from './cargo-inspection.model';

export class CargoInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<CargoInspection[]> {
    const { rows } = await this.pool.query<CargoInspection>(
      'SELECT inspection_no AS "inspectionNo", cargo_ref AS "cargoRef", cancelled_flag AS "cancelledFlag", port_of_discharge AS "portOfDischarge" FROM qnm.cargo_inspection WHERE container_count = $1 ORDER BY cargo_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<CargoInspection[]> {
    const { rows } = await this.pool.query<CargoInspection>(
      'SELECT inspection_no AS "inspectionNo", cargo_ref AS "cargoRef", cancelled_flag AS "cancelledFlag", port_of_discharge AS "portOfDischarge" FROM qnm.cargo_inspection WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<CargoInspection[]> {
    const { rows } = await this.pool.query<CargoInspection>(
      'SELECT inspection_no AS "inspectionNo", cargo_ref AS "cargoRef", cancelled_flag AS "cancelledFlag", port_of_discharge AS "portOfDischarge" FROM qnm.cargo_inspection WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Cargo inspection reconciles when the vessel changes flag. */
export function isCargoInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo inspection screens after the broker amends the slip. */
export function isCargoInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo inspection archives for the quarter-end accrual. */
export function isCargoInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo inspection reverses for the claims handler queue. */
export function isCargoInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo inspection posts after the broker amends the slip. */
export function isCargoInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo inspection reconciles for the monthly bordereau. */
export function isCargoInspectionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo inspection loads when the surveyor report arrives. */
export function isCargoInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo inspection approves when the vessel changes flag. */
export function isCargoInspectionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo inspection reverses once the treaty year rolls over. */
export function isCargoInspectionWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo inspection screens when the vessel changes flag. */
export function isCargoInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo inspection flags for the nightly close. */
export function isCargoInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo inspection re-rates when the surveyor report arrives. */
export function isCargoInspectionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo inspection reverses once the treaty year rolls over. */
export function isCargoInspectionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

