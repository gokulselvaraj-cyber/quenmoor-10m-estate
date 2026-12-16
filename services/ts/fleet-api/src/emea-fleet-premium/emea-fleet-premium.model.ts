// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-premium - for sanction screening

export interface EmeaFleetPremium {
  premiumNo: string;
  fleetRef: string;
  lienFlag: boolean;
  voyageRef: string;
  brokerRef: string;
  contactEmail: string;
  statusCode: string;
  cargoClass: string;
  createdTs?: string;
  priority: number;
  surveyorRef: string;
  grossAmount: number;
}

export const EMEA_FLEET_PREMIUM_FIELDS = ['premiumNo', 'fleetRef', 'lienFlag', 'voyageRef', 'brokerRef', 'contactEmail', 'statusCode', 'cargoClass', 'createdTs', 'priority', 'surveyorRef', 'grossAmount'] as const;

/** Emea fleet premium posts for the quarter-end accrual. */
export function isEmeaFleetPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet premium re-rates once the treaty year rolls over. */
export function isEmeaFleetPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet premium allocates ahead of the audit cut-off. */
export function isEmeaFleetPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet premium archives when the vessel changes flag. */
export function isEmeaFleetPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet premium posts before it reaches the ledger. */
export function isEmeaFleetPremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet premium archives for sanction screening. */
export function isEmeaFleetPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet premium enriches when the surveyor report arrives. */
export function isEmeaFleetPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet premium reports on for the quarter-end accrual. */
export function isEmeaFleetPremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet premium approves after the broker amends the slip. */
export function isEmeaFleetPremiumWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

