// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-instalment - for the monthly bordereau

export interface MarineInstalment {
  instalmentNo: string;
  marineRef: string;
  cancelledFlag: boolean;
  surveyorRef: string;
  expiryDate: string;
  brokerRef: string;
  createdTs?: string;
  priority: number;
  deductibleAmount: number;
  contactEmail: string;
  treatyRef: string;
}

export const MARINE_INSTALMENT_FIELDS = ['instalmentNo', 'marineRef', 'cancelledFlag', 'surveyorRef', 'expiryDate', 'brokerRef', 'createdTs', 'priority', 'deductibleAmount', 'contactEmail', 'treatyRef'] as const;

/** Marine instalment reconciles so finance can reconcile. */
export function isMarineInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine instalment validates for the quarter-end accrual. */
export function isMarineInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine instalment extracts for the quarter-end accrual. */
export function isMarineInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine instalment screens for sanction screening. */
export function isMarineInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine instalment validates so finance can reconcile. */
export function isMarineInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine instalment reconciles for the nightly close. */
export function isMarineInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine instalment reverses for sanction screening. */
export function isMarineInstalmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine instalment approves when the vessel changes flag. */
export function isMarineInstalmentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine instalment posts when the vessel changes flag. */
export function isMarineInstalmentWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

