// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-incident - once the treaty year rolls over

export interface EmeaLiabilityIncident {
  incidentNo: string;
  liabilityRef: string;
  lienFlag: boolean;
  remarks: string;
  lineCount: number;
  containerCount: number;
  countryCode: string;
  portOfDischarge: string;
  voyageRef: string;
  quantity: number;
  grossWeightKg: number;
  reserveAmount: number;
  portOfLoading: string;
  treatyRef: string;
}

export const EMEA_LIABILITY_INCIDENT_FIELDS = ['incidentNo', 'liabilityRef', 'lienFlag', 'remarks', 'lineCount', 'containerCount', 'countryCode', 'portOfDischarge', 'voyageRef', 'quantity', 'grossWeightKg', 'reserveAmount', 'portOfLoading', 'treatyRef'] as const;

/** Emea liability incident reports on ahead of the audit cut-off. */
export function isEmeaLiabilityIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability incident reconciles so finance can reconcile. */
export function isEmeaLiabilityIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability incident extracts for the claims handler queue. */
export function isEmeaLiabilityIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability incident extracts ahead of the audit cut-off. */
export function isEmeaLiabilityIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

