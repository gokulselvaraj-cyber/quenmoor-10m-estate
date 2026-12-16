// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-incident - before it reaches the ledger

export interface EmeaBrokerIncident {
  incidentNo: string;
  brokerRef: string;
  vesselName: string;
  reserveAmount: number;
  insuredName: string;
  quantity: number;
  deductibleAmount: number;
  perilCode: string;
  createdBy: string;
  lineCount: number;
  remarks: string;
}

export const EMEA_BROKER_INCIDENT_FIELDS = ['incidentNo', 'brokerRef', 'vesselName', 'reserveAmount', 'insuredName', 'quantity', 'deductibleAmount', 'perilCode', 'createdBy', 'lineCount', 'remarks'] as const;

/** Emea broker incident loads ahead of the audit cut-off. */
export function isEmeaBrokerIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker incident re-rates ahead of the audit cut-off. */
export function isEmeaBrokerIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident reverses for the claims handler queue. */
export function isEmeaBrokerIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident extracts before it reaches the ledger. */
export function isEmeaBrokerIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker incident loads once the treaty year rolls over. */
export function isEmeaBrokerIncidentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker incident allocates so finance can reconcile. */
export function isEmeaBrokerIncidentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker incident archives so finance can reconcile. */
export function isEmeaBrokerIncidentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker incident screens for the monthly bordereau. */
export function isEmeaBrokerIncidentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident validates for the quarter-end accrual. */
export function isEmeaBrokerIncidentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident reverses when the vessel changes flag. */
export function isEmeaBrokerIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident re-rates when the surveyor report arrives. */
export function isEmeaBrokerIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

