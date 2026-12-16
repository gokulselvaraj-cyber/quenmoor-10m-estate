// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-tariff - when the vessel changes flag

export interface ApacCargoTariff {
  tariffNo: string;
  cargoRef: string;
  deductibleAmount: number;
  perilCode: string;
  statusCode: string;
  lineCount: number;
  voyageRef: string;
  netAmount: number;
  effectiveDate: string;
  quantity: number;
  portOfDischarge: string;
  createdBy: string;
}

export const APAC_CARGO_TARIFF_FIELDS = ['tariffNo', 'cargoRef', 'deductibleAmount', 'perilCode', 'statusCode', 'lineCount', 'voyageRef', 'netAmount', 'effectiveDate', 'quantity', 'portOfDischarge', 'createdBy'] as const;

/** Apac cargo tariff posts for the claims handler queue. */
export function isApacCargoTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo tariff loads once the treaty year rolls over. */
export function isApacCargoTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo tariff extracts when the vessel changes flag. */
export function isApacCargoTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

