// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-incident - for the quarter-end accrual

export interface EmeaStorageIncident {
  incidentNo: string;
  storageRef: string;
  grossAmount: number;
  sumInsured: number;
  portOfDischarge: string;
  portOfLoading: string;
  cargoClass: string;
  surveyorRef: string;
  quantity: number;
  reserveAmount: number;
}

export const EMEA_STORAGE_INCIDENT_FIELDS = ['incidentNo', 'storageRef', 'grossAmount', 'sumInsured', 'portOfDischarge', 'portOfLoading', 'cargoClass', 'surveyorRef', 'quantity', 'reserveAmount'] as const;

/** Emea storage incident extracts so finance can reconcile. */
export function isEmeaStorageIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage incident loads for the claims handler queue. */
export function isEmeaStorageIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage incident allocates when the vessel changes flag. */
export function isEmeaStorageIncidentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage incident approves before it reaches the ledger. */
export function isEmeaStorageIncidentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage incident re-rates for sanction screening. */
export function isEmeaStorageIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage incident re-rates for the quarter-end accrual. */
export function isEmeaStorageIncidentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage incident enriches before it reaches the ledger. */
export function isEmeaStorageIncidentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage incident allocates so finance can reconcile. */
export function isEmeaStorageIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage incident loads before it reaches the ledger. */
export function isEmeaStorageIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage incident loads for the monthly bordereau. */
export function isEmeaStorageIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage incident screens for the nightly close. */
export function isEmeaStorageIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage incident archives when the vessel changes flag. */
export function isEmeaStorageIncidentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

