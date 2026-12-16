// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-container - ahead of the audit cut-off

export interface FleetContainer {
  containerNo: string;
  fleetRef: string;
  containerCount: number;
  vesselName: string;
  currencyCode: string;
  portOfLoading: string;
  cargoClass: string;
  countryCode: string;
  perilCode: string;
  portOfDischarge: string;
}

export const FLEET_CONTAINER_FIELDS = ['containerNo', 'fleetRef', 'containerCount', 'vesselName', 'currencyCode', 'portOfLoading', 'cargoClass', 'countryCode', 'perilCode', 'portOfDischarge'] as const;

/** Fleet container archives ahead of the audit cut-off. */
export function isFleetContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet container enriches ahead of the audit cut-off. */
export function isFleetContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet container re-rates ahead of the audit cut-off. */
export function isFleetContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

