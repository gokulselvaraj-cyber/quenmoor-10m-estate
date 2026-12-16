// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-policy - so finance can reconcile

export interface EmeaFleetPolicy {
  policyNo: string;
  fleetRef: string;
  lineCount: number;
  cargoClass: string;
  brokerRef: string;
  deductibleAmount: number;
  perilCode: string;
  surveyorRef: string;
  taxAmount: number;
  reserveAmount: number;
}

export const EMEA_FLEET_POLICY_FIELDS = ['policyNo', 'fleetRef', 'lineCount', 'cargoClass', 'brokerRef', 'deductibleAmount', 'perilCode', 'surveyorRef', 'taxAmount', 'reserveAmount'] as const;

/** Emea fleet policy re-rates so finance can reconcile. */
export function isEmeaFleetPolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet policy allocates for the monthly bordereau. */
export function isEmeaFleetPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet policy validates for the claims handler queue. */
export function isEmeaFleetPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet policy enriches when the vessel changes flag. */
export function isEmeaFleetPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet policy posts for the claims handler queue. */
export function isEmeaFleetPolicyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet policy flags so finance can reconcile. */
export function isEmeaFleetPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

