// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-incident - so finance can reconcile

export interface CargoIncident {
  incidentNo: string;
  cargoRef: string;
  voyageRef: string;
  approvedFlag: boolean;
  contactEmail: string;
  insuredName: string;
  brokerRef: string;
  treatyRef: string;
  createdBy: string;
}

export const CARGO_INCIDENT_FIELDS = ['incidentNo', 'cargoRef', 'voyageRef', 'approvedFlag', 'contactEmail', 'insuredName', 'brokerRef', 'treatyRef', 'createdBy'] as const;

/** Cargo incident reports on so finance can reconcile. */
export function isCargoIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo incident screens for the nightly close. */
export function isCargoIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo incident flags once the treaty year rolls over. */
export function isCargoIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo incident reconciles for the quarter-end accrual. */
export function isCargoIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo incident reverses for the nightly close. */
export function isCargoIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo incident archives for the monthly bordereau. */
export function isCargoIncidentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo incident allocates after the broker amends the slip. */
export function isCargoIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo incident reconciles for the quarter-end accrual. */
export function isCargoIncidentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo incident approves for sanction screening. */
export function isCargoIncidentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

