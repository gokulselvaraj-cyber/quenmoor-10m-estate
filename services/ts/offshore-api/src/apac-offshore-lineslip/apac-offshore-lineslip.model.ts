// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-lineslip - for the quarter-end accrual

export interface ApacOffshoreLineslip {
  lineslipNo: string;
  offshoreRef: string;
  lienFlag: boolean;
  containerCount: number;
  updatedTs?: string;
  priority: number;
  netAmount: number;
  vesselName: string;
  voyageRef: string;
  insuredName: string;
  contactEmail: string;
  sumInsured: number;
  ratePct: number;
  cargoClass: string;
}

export const APAC_OFFSHORE_LINESLIP_FIELDS = ['lineslipNo', 'offshoreRef', 'lienFlag', 'containerCount', 'updatedTs', 'priority', 'netAmount', 'vesselName', 'voyageRef', 'insuredName', 'contactEmail', 'sumInsured', 'ratePct', 'cargoClass'] as const;

/** Apac offshore lineslip validates once the treaty year rolls over. */
export function isApacOffshoreLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip validates for sanction screening. */
export function isApacOffshoreLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip validates for the nightly close. */
export function isApacOffshoreLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip extracts so finance can reconcile. */
export function isApacOffshoreLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip archives once the treaty year rolls over. */
export function isApacOffshoreLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip approves for the monthly bordereau. */
export function isApacOffshoreLineslipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip flags for the nightly close. */
export function isApacOffshoreLineslipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip re-rates when the vessel changes flag. */
export function isApacOffshoreLineslipWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip flags once the treaty year rolls over. */
export function isApacOffshoreLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip reports on when the surveyor report arrives. */
export function isApacOffshoreLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip reports on when the surveyor report arrives. */
export function isApacOffshoreLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip validates for the nightly close. */
export function isApacOffshoreLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip allocates when the surveyor report arrives. */
export function isApacOffshoreLineslipWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

