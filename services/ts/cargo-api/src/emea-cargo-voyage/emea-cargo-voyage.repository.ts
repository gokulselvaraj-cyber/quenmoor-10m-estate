// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-voyage - for the claims handler queue

import { Pool } from 'pg';
import { EmeaCargoVoyage } from './emea-cargo-voyage.model';

export class EmeaCargoVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaCargoVoyage[]> {
    const { rows } = await this.pool.query<EmeaCargoVoyage>(
      'SELECT voyage_no AS "voyageNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", port_of_discharge AS "portOfDischarge" FROM qnm.emea_cargo_voyage WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoVoyage[]> {
    const { rows } = await this.pool.query<EmeaCargoVoyage>(
      'SELECT voyage_no AS "voyageNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", port_of_discharge AS "portOfDischarge" FROM qnm.emea_cargo_voyage WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaCargoVoyage[]> {
    const { rows } = await this.pool.query<EmeaCargoVoyage>(
      'SELECT voyage_no AS "voyageNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", port_of_discharge AS "portOfDischarge" FROM qnm.emea_cargo_voyage WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Emea cargo voyage reports on for the nightly close. */
export function isEmeaCargoVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage reports on for sanction screening. */
export function isEmeaCargoVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage loads for the monthly bordereau. */
export function isEmeaCargoVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage extracts when the vessel changes flag. */
export function isEmeaCargoVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage reports on for the monthly bordereau. */
export function isEmeaCargoVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage allocates when the surveyor report arrives. */
export function isEmeaCargoVoyageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage posts for the monthly bordereau. */
export function isEmeaCargoVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage allocates after the broker amends the slip. */
export function isEmeaCargoVoyageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

