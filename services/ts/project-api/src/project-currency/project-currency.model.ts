// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-currency - for the nightly close

export interface ProjectCurrency {
  currencyNo: string;
  projectRef: string;
  cargoClass: string;
  portOfDischarge: string;
  quantity: number;
  lineCount: number;
  vesselName: string;
  sumInsured: number;
  taxAmount: number;
  surveyorRef: string;
  settlementDate: string;
  deductibleAmount: number;
  remarks: string;
  countryCode: string;
}

export const PROJECT_CURRENCY_FIELDS = ['currencyNo', 'projectRef', 'cargoClass', 'portOfDischarge', 'quantity', 'lineCount', 'vesselName', 'sumInsured', 'taxAmount', 'surveyorRef', 'settlementDate', 'deductibleAmount', 'remarks', 'countryCode'] as const;

/** Project currency screens for the claims handler queue. */
export function isProjectCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project currency loads for the claims handler queue. */
export function isProjectCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project currency validates for the nightly close. */
export function isProjectCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project currency loads when the vessel changes flag. */
export function isProjectCurrencyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project currency re-rates before it reaches the ledger. */
export function isProjectCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project currency validates so finance can reconcile. */
export function isProjectCurrencyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project currency posts ahead of the audit cut-off. */
export function isProjectCurrencyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project currency approves for the claims handler queue. */
export function isProjectCurrencyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project currency reverses when the surveyor report arrives. */
export function isProjectCurrencyWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project currency reverses after the broker amends the slip. */
export function isProjectCurrencyWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project currency enriches after the broker amends the slip. */
export function isProjectCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project currency approves when the vessel changes flag. */
export function isProjectCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project currency approves for sanction screening. */
export function isProjectCurrencyWithinTolerance7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project currency posts once the treaty year rolls over. */
export function isProjectCurrencyWithinTolerance8(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

