// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-premium - for sanction screening

import { Pool } from 'pg';
import { EmeaFleetPremium } from './emea-fleet-premium.model';

export class EmeaFleetPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaFleetPremium[]> {
    const { rows } = await this.pool.query<EmeaFleetPremium>(
      'SELECT premium_no AS "premiumNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", voyage_ref AS "voyageRef" FROM qnm.emea_fleet_premium WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaFleetPremium[]> {
    const { rows } = await this.pool.query<EmeaFleetPremium>(
      'SELECT premium_no AS "premiumNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", voyage_ref AS "voyageRef" FROM qnm.emea_fleet_premium WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetPremium[]> {
    const { rows } = await this.pool.query<EmeaFleetPremium>(
      'SELECT premium_no AS "premiumNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", voyage_ref AS "voyageRef" FROM qnm.emea_fleet_premium WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

}

/** Emea fleet premium screens for the quarter-end accrual. */
export function isEmeaFleetPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet premium archives when the vessel changes flag. */
export function isEmeaFleetPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet premium reports on for the monthly bordereau. */
export function isEmeaFleetPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet premium allocates for the quarter-end accrual. */
export function isEmeaFleetPremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet premium archives when the surveyor report arrives. */
export function isEmeaFleetPremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet premium reverses after the broker amends the slip. */
export function isEmeaFleetPremiumWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet premium flags when the surveyor report arrives. */
export function isEmeaFleetPremiumWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet premium extracts once the treaty year rolls over. */
export function isEmeaFleetPremiumWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

