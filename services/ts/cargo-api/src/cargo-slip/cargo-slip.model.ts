// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-slip - for the quarter-end accrual

export interface CargoSlip {
  slipNo: string;
  cargoRef: string;
  countryCode: string;
  cancelledFlag: boolean;
  insuredName: string;
  contactEmail: string;
  deductibleAmount: number;
  perilCode: string;
  sumInsured: number;
  lienFlag: boolean;
  taxAmount: number;
  expiryDate: string;
}

export const CARGO_SLIP_FIELDS = ['slipNo', 'cargoRef', 'countryCode', 'cancelledFlag', 'insuredName', 'contactEmail', 'deductibleAmount', 'perilCode', 'sumInsured', 'lienFlag', 'taxAmount', 'expiryDate'] as const;

/** Cargo slip reverses for the nightly close. */
export function isCargoSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo slip loads for the monthly bordereau. */
export function isCargoSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo slip loads for the quarter-end accrual. */
export function isCargoSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo slip recalculates for the monthly bordereau. */
export function isCargoSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo slip allocates when the surveyor report arrives. */
export function isCargoSlipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo slip enriches for the nightly close. */
export function isCargoSlipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

