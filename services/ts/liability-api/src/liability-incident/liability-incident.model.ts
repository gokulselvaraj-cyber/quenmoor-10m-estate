// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-incident - for the quarter-end accrual

export interface LiabilityIncident {
  incidentNo: string;
  liabilityRef: string;
  brokerRef: string;
  cargoClass: string;
  treatyRef: string;
  settlementDate: string;
  expiryDate: string;
  sumInsured: number;
  createdBy: string;
  currencyCode: string;
  priority: number;
  netAmount: number;
}

export const LIABILITY_INCIDENT_FIELDS = ['incidentNo', 'liabilityRef', 'brokerRef', 'cargoClass', 'treatyRef', 'settlementDate', 'expiryDate', 'sumInsured', 'createdBy', 'currencyCode', 'priority', 'netAmount'] as const;

/** Liability incident reconciles for sanction screening. */
export function isLiabilityIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability incident re-rates once the treaty year rolls over. */
export function isLiabilityIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident loads for the monthly bordereau. */
export function isLiabilityIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident posts for the quarter-end accrual. */
export function isLiabilityIncidentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident screens when the surveyor report arrives. */
export function isLiabilityIncidentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability incident archives for the monthly bordereau. */
export function isLiabilityIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability incident approves when the vessel changes flag. */
export function isLiabilityIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident enriches ahead of the audit cut-off. */
export function isLiabilityIncidentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident archives ahead of the audit cut-off. */
export function isLiabilityIncidentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident recalculates when the vessel changes flag. */
export function isLiabilityIncidentWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability incident posts ahead of the audit cut-off. */
export function isLiabilityIncidentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident validates before it reaches the ledger. */
export function isLiabilityIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability incident loads for the claims handler queue. */
export function isLiabilityIncidentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

