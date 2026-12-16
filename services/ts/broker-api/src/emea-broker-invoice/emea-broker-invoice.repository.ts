// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-invoice - so finance can reconcile

import { Pool } from 'pg';
import { EmeaBrokerInvoice } from './emea-broker-invoice.model';

export class EmeaBrokerInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByInvoiceNo(invoiceNo: string): Promise<EmeaBrokerInvoice[]> {
    const { rows } = await this.pool.query<EmeaBrokerInvoice>(
      'SELECT invoice_no AS "invoiceNo", broker_ref AS "brokerRef", cargo_class AS "cargoClass", tax_amount AS "taxAmount" FROM qnm.emea_broker_invoice WHERE invoice_no = $1 ORDER BY broker_ref LIMIT 500',
      [invoiceNo],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaBrokerInvoice[]> {
    const { rows } = await this.pool.query<EmeaBrokerInvoice>(
      'SELECT invoice_no AS "invoiceNo", broker_ref AS "brokerRef", cargo_class AS "cargoClass", tax_amount AS "taxAmount" FROM qnm.emea_broker_invoice WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByInvoiceNo2(invoiceNo: string): Promise<EmeaBrokerInvoice[]> {
    const { rows } = await this.pool.query<EmeaBrokerInvoice>(
      'SELECT invoice_no AS "invoiceNo", broker_ref AS "brokerRef", cargo_class AS "cargoClass", tax_amount AS "taxAmount" FROM qnm.emea_broker_invoice WHERE invoice_no = $1 ORDER BY broker_ref LIMIT 100',
      [invoiceNo],
    );
    return rows;
  }

}

/** Emea broker invoice archives once the treaty year rolls over. */
export function isEmeaBrokerInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker invoice reports on when the surveyor report arrives. */
export function isEmeaBrokerInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

