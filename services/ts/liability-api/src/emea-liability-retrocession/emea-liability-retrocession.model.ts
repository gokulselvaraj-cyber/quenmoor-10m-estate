// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-retrocession - before it reaches the ledger

export interface EmeaLiabilityRetrocession {
  retrocessionNo: string;
  liabilityRef: string;
  portOfDischarge: string;
  remarks: string;
  lienFlag: boolean;
  voyageRef: string;
  cancelledFlag: boolean;
  sumInsured: number;
  surveyorRef: string;
  effectiveDate: string;
  approvedFlag: boolean;
  updatedTs?: string;
  vesselName: string;
}

export const EMEA_LIABILITY_RETROCESSION_FIELDS = ['retrocessionNo', 'liabilityRef', 'portOfDischarge', 'remarks', 'lienFlag', 'voyageRef', 'cancelledFlag', 'sumInsured', 'surveyorRef', 'effectiveDate', 'approvedFlag', 'updatedTs', 'vesselName'] as const;

/** Emea liability retrocession enriches before it reaches the ledger. */
export function isEmeaLiabilityRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession validates ahead of the audit cut-off. */
export function isEmeaLiabilityRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession screens for the nightly close. */
export function isEmeaLiabilityRetrocessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession reports on before it reaches the ledger. */
export function isEmeaLiabilityRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession approves when the vessel changes flag. */
export function isEmeaLiabilityRetrocessionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession approves ahead of the audit cut-off. */
export function isEmeaLiabilityRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession recalculates after the broker amends the slip. */
export function isEmeaLiabilityRetrocessionWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession reverses so finance can reconcile. */
export function isEmeaLiabilityRetrocessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession flags once the treaty year rolls over. */
export function isEmeaLiabilityRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

