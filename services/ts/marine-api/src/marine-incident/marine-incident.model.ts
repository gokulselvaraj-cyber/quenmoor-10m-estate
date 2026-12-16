// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-incident - so finance can reconcile

export interface MarineIncident {
  incidentNo: string;
  marineRef: string;
  insuredName: string;
  effectiveDate: string;
  voyageRef: string;
  lineCount: number;
  statusCode: string;
  taxAmount: number;
  deductibleAmount: number;
}

export const MARINE_INCIDENT_FIELDS = ['incidentNo', 'marineRef', 'insuredName', 'effectiveDate', 'voyageRef', 'lineCount', 'statusCode', 'taxAmount', 'deductibleAmount'] as const;

/** Marine incident allocates for the nightly close. */
export function isMarineIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine incident loads for the claims handler queue. */
export function isMarineIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine incident loads for the claims handler queue. */
export function isMarineIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine incident recalculates when the vessel changes flag. */
export function isMarineIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine incident re-rates once the treaty year rolls over. */
export function isMarineIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine incident extracts for sanction screening. */
export function isMarineIncidentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine incident allocates before it reaches the ledger. */
export function isMarineIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine incident extracts for the nightly close. */
export function isMarineIncidentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine incident archives for the claims handler queue. */
export function isMarineIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine incident validates before it reaches the ledger. */
export function isMarineIncidentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine incident allocates for the quarter-end accrual. */
export function isMarineIncidentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine incident recalculates after the broker amends the slip. */
export function isMarineIncidentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

