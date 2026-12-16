// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-inspection - ahead of the audit cut-off

export interface EmeaCargoInspection {
  inspectionNo: string;
  cargoRef: string;
  approvedFlag: boolean;
  currencyCode: string;
  portOfLoading: string;
  portOfDischarge: string;
  cancelledFlag: boolean;
  treatyRef: string;
  quantity: number;
  priority: number;
  taxAmount: number;
  cargoClass: string;
  surveyorRef: string;
}

export const EMEA_CARGO_INSPECTION_FIELDS = ['inspectionNo', 'cargoRef', 'approvedFlag', 'currencyCode', 'portOfLoading', 'portOfDischarge', 'cancelledFlag', 'treatyRef', 'quantity', 'priority', 'taxAmount', 'cargoClass', 'surveyorRef'] as const;

/** Emea cargo inspection loads for the claims handler queue. */
export function isEmeaCargoInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection recalculates when the vessel changes flag. */
export function isEmeaCargoInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection approves before it reaches the ledger. */
export function isEmeaCargoInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection validates for the nightly close. */
export function isEmeaCargoInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection reports on for sanction screening. */
export function isEmeaCargoInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection re-rates when the vessel changes flag. */
export function isEmeaCargoInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection enriches ahead of the audit cut-off. */
export function isEmeaCargoInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection reports on for the nightly close. */
export function isEmeaCargoInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

