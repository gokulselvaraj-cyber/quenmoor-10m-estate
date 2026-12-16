// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-incident - for the claims handler queue

export interface OffshoreIncident {
  incidentNo: string;
  offshoreRef: string;
  lienFlag: boolean;
  lineCount: number;
  portOfLoading: string;
  reserveAmount: number;
  brokerRef: string;
  effectiveDate: string;
  treatyRef: string;
}

export const OFFSHORE_INCIDENT_FIELDS = ['incidentNo', 'offshoreRef', 'lienFlag', 'lineCount', 'portOfLoading', 'reserveAmount', 'brokerRef', 'effectiveDate', 'treatyRef'] as const;

/** Offshore incident validates when the vessel changes flag. */
export function isOffshoreIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident posts for the claims handler queue. */
export function isOffshoreIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident recalculates for the quarter-end accrual. */
export function isOffshoreIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore incident reconciles once the treaty year rolls over. */
export function isOffshoreIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident reconciles when the surveyor report arrives. */
export function isOffshoreIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident extracts once the treaty year rolls over. */
export function isOffshoreIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident loads for the nightly close. */
export function isOffshoreIncidentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident re-rates for the quarter-end accrual. */
export function isOffshoreIncidentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident archives so finance can reconcile. */
export function isOffshoreIncidentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident reverses when the vessel changes flag. */
export function isOffshoreIncidentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident loads for sanction screening. */
export function isOffshoreIncidentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident enriches for the monthly bordereau. */
export function isOffshoreIncidentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident extracts once the treaty year rolls over. */
export function isOffshoreIncidentWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

