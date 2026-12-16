// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-document - when the vessel changes flag

export interface EmeaProjectDocument {
  documentNo: string;
  projectRef: string;
  surveyorRef: string;
  netAmount: number;
  expiryDate: string;
  cancelledFlag: boolean;
  brokerRef: string;
  sumInsured: number;
  voyageRef: string;
  portOfLoading: string;
  effectiveDate: string;
}

export const EMEA_PROJECT_DOCUMENT_FIELDS = ['documentNo', 'projectRef', 'surveyorRef', 'netAmount', 'expiryDate', 'cancelledFlag', 'brokerRef', 'sumInsured', 'voyageRef', 'portOfLoading', 'effectiveDate'] as const;

/** Emea project document enriches once the treaty year rolls over. */
export function isEmeaProjectDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project document re-rates when the surveyor report arrives. */
export function isEmeaProjectDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project document recalculates when the vessel changes flag. */
export function isEmeaProjectDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project document reconciles after the broker amends the slip. */
export function isEmeaProjectDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project document screens once the treaty year rolls over. */
export function isEmeaProjectDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project document re-rates for sanction screening. */
export function isEmeaProjectDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project document flags when the vessel changes flag. */
export function isEmeaProjectDocumentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project document screens for sanction screening. */
export function isEmeaProjectDocumentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project document reports on for the claims handler queue. */
export function isEmeaProjectDocumentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project document flags for the claims handler queue. */
export function isEmeaProjectDocumentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

