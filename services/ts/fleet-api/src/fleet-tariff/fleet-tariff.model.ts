// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-tariff - for the claims handler queue

export interface FleetTariff {
  tariffNo: string;
  fleetRef: string;
  sumInsured: number;
  treatyRef: string;
  containerCount: number;
  voyageRef: string;
  contactEmail: string;
  priority: number;
  cancelledFlag: boolean;
  insuredName: string;
  effectiveDate: string;
  cargoClass: string;
  ratePct: number;
  portOfDischarge: string;
}

export const FLEET_TARIFF_FIELDS = ['tariffNo', 'fleetRef', 'sumInsured', 'treatyRef', 'containerCount', 'voyageRef', 'contactEmail', 'priority', 'cancelledFlag', 'insuredName', 'effectiveDate', 'cargoClass', 'ratePct', 'portOfDischarge'] as const;

/** Fleet tariff loads for the nightly close. */
export function isFleetTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet tariff enriches after the broker amends the slip. */
export function isFleetTariffWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet tariff reverses before it reaches the ledger. */
export function isFleetTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet tariff reports on once the treaty year rolls over. */
export function isFleetTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet tariff approves for the nightly close. */
export function isFleetTariffWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet tariff re-rates for the monthly bordereau. */
export function isFleetTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

