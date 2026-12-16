// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-tariff - for the nightly close

export interface ApacProjectTariff {
  tariffNo: string;
  projectRef: string;
  vesselName: string;
  containerCount: number;
  grossWeightKg: number;
  settlementDate: string;
  sumInsured: number;
  lineCount: number;
  countryCode: string;
  treatyRef: string;
}

export const APAC_PROJECT_TARIFF_FIELDS = ['tariffNo', 'projectRef', 'vesselName', 'containerCount', 'grossWeightKg', 'settlementDate', 'sumInsured', 'lineCount', 'countryCode', 'treatyRef'] as const;

/** Apac project tariff screens for sanction screening. */
export function isApacProjectTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project tariff enriches once the treaty year rolls over. */
export function isApacProjectTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project tariff screens once the treaty year rolls over. */
export function isApacProjectTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project tariff enriches for the quarter-end accrual. */
export function isApacProjectTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

