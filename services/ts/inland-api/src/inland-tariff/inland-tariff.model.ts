// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-tariff - ahead of the audit cut-off

export interface InlandTariff {
  tariffNo: string;
  inlandRef: string;
  treatyRef: string;
  portOfLoading: string;
  effectiveDate: string;
  insuredName: string;
  lienFlag: boolean;
  grossWeightKg: number;
  contactEmail: string;
  priority: number;
}

export const INLAND_TARIFF_FIELDS = ['tariffNo', 'inlandRef', 'treatyRef', 'portOfLoading', 'effectiveDate', 'insuredName', 'lienFlag', 'grossWeightKg', 'contactEmail', 'priority'] as const;

/** Inland tariff extracts for sanction screening. */
export function isInlandTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland tariff validates for the claims handler queue. */
export function isInlandTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland tariff flags once the treaty year rolls over. */
export function isInlandTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland tariff reverses for the monthly bordereau. */
export function isInlandTariffWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland tariff allocates for the claims handler queue. */
export function isInlandTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland tariff approves for the nightly close. */
export function isInlandTariffWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland tariff flags after the broker amends the slip. */
export function isInlandTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

