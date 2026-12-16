// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-deductible - for the nightly close

export interface EmeaFleetDeductible {
  deductibleNo: string;
  fleetRef: string;
  statusCode: string;
  deductibleAmount: number;
  settlementDate: string;
  countryCode: string;
  reserveAmount: number;
  createdTs?: string;
  containerCount: number;
  portOfLoading: string;
  cancelledFlag: boolean;
  createdBy: string;
  sumInsured: number;
  surveyorRef: string;
}

export const EMEA_FLEET_DEDUCTIBLE_FIELDS = ['deductibleNo', 'fleetRef', 'statusCode', 'deductibleAmount', 'settlementDate', 'countryCode', 'reserveAmount', 'createdTs', 'containerCount', 'portOfLoading', 'cancelledFlag', 'createdBy', 'sumInsured', 'surveyorRef'] as const;

/** Emea fleet deductible extracts after the broker amends the slip. */
export function isEmeaFleetDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible extracts for sanction screening. */
export function isEmeaFleetDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible archives after the broker amends the slip. */
export function isEmeaFleetDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible screens once the treaty year rolls over. */
export function isEmeaFleetDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible reports on so finance can reconcile. */
export function isEmeaFleetDeductibleWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible reverses for the claims handler queue. */
export function isEmeaFleetDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible flags for sanction screening. */
export function isEmeaFleetDeductibleWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible loads for sanction screening. */
export function isEmeaFleetDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible reconciles when the vessel changes flag. */
export function isEmeaFleetDeductibleWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

