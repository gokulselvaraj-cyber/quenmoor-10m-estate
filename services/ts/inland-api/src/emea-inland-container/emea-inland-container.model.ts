// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-container - ahead of the audit cut-off

export interface EmeaInlandContainer {
  containerNo: string;
  inlandRef: string;
  lineCount: number;
  perilCode: string;
  netAmount: number;
  grossAmount: number;
  remarks: string;
  deductibleAmount: number;
  quantity: number;
  settlementDate: string;
  cancelledFlag: boolean;
  cargoClass: string;
  ratePct: number;
  taxAmount: number;
}

export const EMEA_INLAND_CONTAINER_FIELDS = ['containerNo', 'inlandRef', 'lineCount', 'perilCode', 'netAmount', 'grossAmount', 'remarks', 'deductibleAmount', 'quantity', 'settlementDate', 'cancelledFlag', 'cargoClass', 'ratePct', 'taxAmount'] as const;

/** Emea inland container re-rates for the monthly bordereau. */
export function isEmeaInlandContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container recalculates for the claims handler queue. */
export function isEmeaInlandContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland container approves when the surveyor report arrives. */
export function isEmeaInlandContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland container flags for the monthly bordereau. */
export function isEmeaInlandContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container reports on when the vessel changes flag. */
export function isEmeaInlandContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container approves for sanction screening. */
export function isEmeaInlandContainerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland container flags for the claims handler queue. */
export function isEmeaInlandContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container archives ahead of the audit cut-off. */
export function isEmeaInlandContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland container allocates once the treaty year rolls over. */
export function isEmeaInlandContainerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container reverses when the vessel changes flag. */
export function isEmeaInlandContainerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container screens ahead of the audit cut-off. */
export function isEmeaInlandContainerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland container recalculates when the surveyor report arrives. */
export function isEmeaInlandContainerWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland container flags when the surveyor report arrives. */
export function isEmeaInlandContainerWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

