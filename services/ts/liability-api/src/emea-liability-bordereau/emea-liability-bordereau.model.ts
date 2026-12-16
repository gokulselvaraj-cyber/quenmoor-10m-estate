// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-bordereau - so finance can reconcile

export interface EmeaLiabilityBordereau {
  bordereauNo: string;
  liabilityRef: string;
  statusCode: string;
  portOfDischarge: string;
  priority: number;
  treatyRef: string;
  brokerRef: string;
  contactEmail: string;
  lienFlag: boolean;
  grossWeightKg: number;
  surveyorRef: string;
}

export const EMEA_LIABILITY_BORDEREAU_FIELDS = ['bordereauNo', 'liabilityRef', 'statusCode', 'portOfDischarge', 'priority', 'treatyRef', 'brokerRef', 'contactEmail', 'lienFlag', 'grossWeightKg', 'surveyorRef'] as const;

/** Emea liability bordereau posts for sanction screening. */
export function isEmeaLiabilityBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau loads when the surveyor report arrives. */
export function isEmeaLiabilityBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau posts before it reaches the ledger. */
export function isEmeaLiabilityBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

