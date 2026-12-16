// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-bordereau - once the treaty year rolls over

export interface EmeaFleetBordereau {
  bordereauNo: string;
  fleetRef: string;
  lineCount: number;
  grossAmount: number;
  sumInsured: number;
  vesselName: string;
  cargoClass: string;
  portOfLoading: string;
  currencyCode: string;
  cancelledFlag: boolean;
  ratePct: number;
  containerCount: number;
  reserveAmount: number;
}

export const EMEA_FLEET_BORDEREAU_FIELDS = ['bordereauNo', 'fleetRef', 'lineCount', 'grossAmount', 'sumInsured', 'vesselName', 'cargoClass', 'portOfLoading', 'currencyCode', 'cancelledFlag', 'ratePct', 'containerCount', 'reserveAmount'] as const;

/** Emea fleet bordereau reports on for the claims handler queue. */
export function isEmeaFleetBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau loads ahead of the audit cut-off. */
export function isEmeaFleetBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau approves for the quarter-end accrual. */
export function isEmeaFleetBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau archives ahead of the audit cut-off. */
export function isEmeaFleetBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

