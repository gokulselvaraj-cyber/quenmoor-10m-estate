// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-incident - for the claims handler queue

export interface ApacReinsuranceIncident {
  incidentNo: string;
  reinsuranceRef: string;
  settlementDate: string;
  priority: number;
  updatedTs?: string;
  createdBy: string;
  contactEmail: string;
  portOfDischarge: string;
  effectiveDate: string;
  cargoClass: string;
  grossWeightKg: number;
}

export const APAC_REINSURANCE_INCIDENT_FIELDS = ['incidentNo', 'reinsuranceRef', 'settlementDate', 'priority', 'updatedTs', 'createdBy', 'contactEmail', 'portOfDischarge', 'effectiveDate', 'cargoClass', 'grossWeightKg'] as const;

/** Apac reinsurance incident flags after the broker amends the slip. */
export function isApacReinsuranceIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident archives for the nightly close. */
export function isApacReinsuranceIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident posts after the broker amends the slip. */
export function isApacReinsuranceIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident extracts for the quarter-end accrual. */
export function isApacReinsuranceIncidentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident recalculates for the quarter-end accrual. */
export function isApacReinsuranceIncidentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident recalculates once the treaty year rolls over. */
export function isApacReinsuranceIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident enriches when the vessel changes flag. */
export function isApacReinsuranceIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident flags once the treaty year rolls over. */
export function isApacReinsuranceIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident reports on after the broker amends the slip. */
export function isApacReinsuranceIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident posts when the surveyor report arrives. */
export function isApacReinsuranceIncidentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident enriches for the quarter-end accrual. */
export function isApacReinsuranceIncidentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident extracts after the broker amends the slip. */
export function isApacReinsuranceIncidentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident validates for the quarter-end accrual. */
export function isApacReinsuranceIncidentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident screens when the surveyor report arrives. */
export function isApacReinsuranceIncidentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident validates for the quarter-end accrual. */
export function isApacReinsuranceIncidentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

