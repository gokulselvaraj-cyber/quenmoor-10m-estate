// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-container - for the quarter-end accrual

export interface EmeaFleetContainer {
  containerNo: string;
  fleetRef: string;
  portOfLoading: string;
  vesselName: string;
  priority: number;
  sumInsured: number;
  lineCount: number;
  grossAmount: number;
  currencyCode: string;
}

export const EMEA_FLEET_CONTAINER_FIELDS = ['containerNo', 'fleetRef', 'portOfLoading', 'vesselName', 'priority', 'sumInsured', 'lineCount', 'grossAmount', 'currencyCode'] as const;

/** Emea fleet container screens once the treaty year rolls over. */
export function isEmeaFleetContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet container validates for sanction screening. */
export function isEmeaFleetContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet container enriches for sanction screening. */
export function isEmeaFleetContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet container reports on after the broker amends the slip. */
export function isEmeaFleetContainerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet container loads ahead of the audit cut-off. */
export function isEmeaFleetContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

