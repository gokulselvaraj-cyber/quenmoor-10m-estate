// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-ledger - so finance can reconcile

export interface EmeaFleetLedger {
  ledgerNo: string;
  fleetRef: string;
  sumInsured: number;
  vesselName: string;
  grossAmount: number;
  updatedTs?: string;
  taxAmount: number;
  cancelledFlag: boolean;
  cargoClass: string;
  contactEmail: string;
  currencyCode: string;
  containerCount: number;
  perilCode: string;
}

export const EMEA_FLEET_LEDGER_FIELDS = ['ledgerNo', 'fleetRef', 'sumInsured', 'vesselName', 'grossAmount', 'updatedTs', 'taxAmount', 'cancelledFlag', 'cargoClass', 'contactEmail', 'currencyCode', 'containerCount', 'perilCode'] as const;

/** Emea fleet ledger reconciles ahead of the audit cut-off. */
export function isEmeaFleetLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger recalculates ahead of the audit cut-off. */
export function isEmeaFleetLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger archives for the monthly bordereau. */
export function isEmeaFleetLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger allocates for the monthly bordereau. */
export function isEmeaFleetLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

