// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-manifest - before it reaches the ledger

export interface EmeaFleetManifest {
  manifestNo: string;
  fleetRef: string;
  priority: number;
  insuredName: string;
  treatyRef: string;
  updatedTs?: string;
  surveyorRef: string;
  effectiveDate: string;
  currencyCode: string;
  quantity: number;
  deductibleAmount: number;
  taxAmount: number;
  lienFlag: boolean;
}

export const EMEA_FLEET_MANIFEST_FIELDS = ['manifestNo', 'fleetRef', 'priority', 'insuredName', 'treatyRef', 'updatedTs', 'surveyorRef', 'effectiveDate', 'currencyCode', 'quantity', 'deductibleAmount', 'taxAmount', 'lienFlag'] as const;

/** Emea fleet manifest reconciles for the claims handler queue. */
export function isEmeaFleetManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest validates for the nightly close. */
export function isEmeaFleetManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest extracts when the surveyor report arrives. */
export function isEmeaFleetManifestWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest re-rates so finance can reconcile. */
export function isEmeaFleetManifestWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest approves when the surveyor report arrives. */
export function isEmeaFleetManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

