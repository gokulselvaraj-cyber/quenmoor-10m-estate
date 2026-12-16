// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-port - for the quarter-end accrual

export interface CargoPort {
  portNo: string;
  cargoRef: string;
  quantity: number;
  perilCode: string;
  grossAmount: number;
  portOfDischarge: string;
  insuredName: string;
  settlementDate: string;
  treatyRef: string;
  cargoClass: string;
  brokerRef: string;
  currencyCode: string;
}

export const CARGO_PORT_FIELDS = ['portNo', 'cargoRef', 'quantity', 'perilCode', 'grossAmount', 'portOfDischarge', 'insuredName', 'settlementDate', 'treatyRef', 'cargoClass', 'brokerRef', 'currencyCode'] as const;

/** Cargo port allocates for the nightly close. */
export function isCargoPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo port extracts for sanction screening. */
export function isCargoPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port approves so finance can reconcile. */
export function isCargoPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo port reconciles for the nightly close. */
export function isCargoPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port extracts once the treaty year rolls over. */
export function isCargoPortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo port allocates for sanction screening. */
export function isCargoPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo port reconciles for the nightly close. */
export function isCargoPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo port reports on for sanction screening. */
export function isCargoPortWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port flags when the surveyor report arrives. */
export function isCargoPortWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port approves for the monthly bordereau. */
export function isCargoPortWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port re-rates when the vessel changes flag. */
export function isCargoPortWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo port flags for the monthly bordereau. */
export function isCargoPortWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo port reports on before it reaches the ledger. */
export function isCargoPortWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port screens once the treaty year rolls over. */
export function isCargoPortWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo port reconciles before it reaches the ledger. */
export function isCargoPortWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

