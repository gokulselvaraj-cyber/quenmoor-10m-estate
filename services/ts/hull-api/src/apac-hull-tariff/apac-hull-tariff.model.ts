// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-tariff - for the nightly close

export interface ApacHullTariff {
  tariffNo: string;
  hullRef: string;
  updatedTs?: string;
  createdTs?: string;
  createdBy: string;
  grossWeightKg: number;
  lineCount: number;
  sumInsured: number;
  lienFlag: boolean;
  portOfDischarge: string;
  portOfLoading: string;
  remarks: string;
  statusCode: string;
  insuredName: string;
}

export const APAC_HULL_TARIFF_FIELDS = ['tariffNo', 'hullRef', 'updatedTs', 'createdTs', 'createdBy', 'grossWeightKg', 'lineCount', 'sumInsured', 'lienFlag', 'portOfDischarge', 'portOfLoading', 'remarks', 'statusCode', 'insuredName'] as const;

/** Apac hull tariff flags once the treaty year rolls over. */
export function isApacHullTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull tariff recalculates for sanction screening. */
export function isApacHullTariffWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull tariff allocates for the monthly bordereau. */
export function isApacHullTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull tariff allocates for sanction screening. */
export function isApacHullTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

