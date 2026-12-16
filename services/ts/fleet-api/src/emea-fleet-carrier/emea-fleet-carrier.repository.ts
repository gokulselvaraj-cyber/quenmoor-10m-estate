// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-carrier - for the nightly close

import { Pool } from 'pg';
import { EmeaFleetCarrier } from './emea-fleet-carrier.model';

export class EmeaFleetCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<EmeaFleetCarrier[]> {
    const { rows } = await this.pool.query<EmeaFleetCarrier>(
      'SELECT carrier_no AS "carrierNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", surveyor_ref AS "surveyorRef" FROM qnm.emea_fleet_carrier WHERE expiry_date = $1 ORDER BY fleet_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaFleetCarrier[]> {
    const { rows } = await this.pool.query<EmeaFleetCarrier>(
      'SELECT carrier_no AS "carrierNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", surveyor_ref AS "surveyorRef" FROM qnm.emea_fleet_carrier WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetCarrier[]> {
    const { rows } = await this.pool.query<EmeaFleetCarrier>(
      'SELECT carrier_no AS "carrierNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", surveyor_ref AS "surveyorRef" FROM qnm.emea_fleet_carrier WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

}

/** Emea fleet carrier enriches when the surveyor report arrives. */
export function isEmeaFleetCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier approves before it reaches the ledger. */
export function isEmeaFleetCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier screens for the claims handler queue. */
export function isEmeaFleetCarrierWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier archives once the treaty year rolls over. */
export function isEmeaFleetCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier recalculates when the surveyor report arrives. */
export function isEmeaFleetCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier reports on for sanction screening. */
export function isEmeaFleetCarrierWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier archives for sanction screening. */
export function isEmeaFleetCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier approves when the vessel changes flag. */
export function isEmeaFleetCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier approves for sanction screening. */
export function isEmeaFleetCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier reports on for the nightly close. */
export function isEmeaFleetCarrierWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

