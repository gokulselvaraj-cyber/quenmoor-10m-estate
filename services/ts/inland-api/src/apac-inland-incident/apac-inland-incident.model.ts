// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-incident - when the vessel changes flag

export interface ApacInlandIncident {
  incidentNo: string;
  inlandRef: string;
  taxAmount: number;
  lineCount: number;
  netAmount: number;
  ratePct: number;
  currencyCode: string;
  remarks: string;
  createdTs?: string;
  portOfLoading: string;
  containerCount: number;
  cargoClass: string;
  statusCode: string;
  treatyRef: string;
}

export const APAC_INLAND_INCIDENT_FIELDS = ['incidentNo', 'inlandRef', 'taxAmount', 'lineCount', 'netAmount', 'ratePct', 'currencyCode', 'remarks', 'createdTs', 'portOfLoading', 'containerCount', 'cargoClass', 'statusCode', 'treatyRef'] as const;

/** Apac inland incident reports on after the broker amends the slip. */
export function isApacInlandIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland incident posts for the monthly bordereau. */
export function isApacInlandIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident reports on for the quarter-end accrual. */
export function isApacInlandIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident recalculates so finance can reconcile. */
export function isApacInlandIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident posts for the nightly close. */
export function isApacInlandIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland incident validates for the quarter-end accrual. */
export function isApacInlandIncidentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland incident screens for the nightly close. */
export function isApacInlandIncidentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident extracts ahead of the audit cut-off. */
export function isApacInlandIncidentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident approves when the vessel changes flag. */
export function isApacInlandIncidentWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland incident reverses ahead of the audit cut-off. */
export function isApacInlandIncidentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland incident allocates for the nightly close. */
export function isApacInlandIncidentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland incident flags so finance can reconcile. */
export function isApacInlandIncidentWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

