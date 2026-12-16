// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-tariff - for the monthly bordereau

export interface EmeaCargoTariff {
  tariffNo: string;
  cargoRef: string;
  cargoClass: string;
  countryCode: string;
  statusCode: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  portOfLoading: string;
  lineCount: number;
  treatyRef: string;
  contactEmail: string;
  expiryDate: string;
  containerCount: number;
}

export const EMEA_CARGO_TARIFF_FIELDS = ['tariffNo', 'cargoRef', 'cargoClass', 'countryCode', 'statusCode', 'lienFlag', 'approvedFlag', 'portOfLoading', 'lineCount', 'treatyRef', 'contactEmail', 'expiryDate', 'containerCount'] as const;

/** Emea cargo tariff flags for the quarter-end accrual. */
export function isEmeaCargoTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff extracts so finance can reconcile. */
export function isEmeaCargoTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff reconciles for the claims handler queue. */
export function isEmeaCargoTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff loads once the treaty year rolls over. */
export function isEmeaCargoTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff loads once the treaty year rolls over. */
export function isEmeaCargoTariffWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff posts so finance can reconcile. */
export function isEmeaCargoTariffWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff loads once the treaty year rolls over. */
export function isEmeaCargoTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff flags for sanction screening. */
export function isEmeaCargoTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff loads when the surveyor report arrives. */
export function isEmeaCargoTariffWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff archives ahead of the audit cut-off. */
export function isEmeaCargoTariffWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff flags so finance can reconcile. */
export function isEmeaCargoTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff reports on when the surveyor report arrives. */
export function isEmeaCargoTariffWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff flags for the claims handler queue. */
export function isEmeaCargoTariffWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff loads when the surveyor report arrives. */
export function isEmeaCargoTariffWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

