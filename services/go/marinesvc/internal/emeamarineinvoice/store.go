// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineInvoiceByInvoiceNo returns every emea marine invoice matching the invoice no.
func (s *Store) FindEmeaMarineInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]EmeaMarineInvoice, error) {
	const q = `SELECT invoice_no, marine_ref, approved_flag, port_of_loading, broker_ref, updated_ts
		FROM qnm.emea_marine_invoice WHERE invoice_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineInvoice
	for rows.Next() {
		var r EmeaMarineInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.MarineRef, &r.ApprovedFlag, &r.PortOfLoading, &r.BrokerRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineInvoiceWithinLimit enriches emea marine invoice for sanction screening.
func IsEmeaMarineInvoiceWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaMarineInvoiceWithinAppetite2 reports on emea marine invoice for the nightly close.
func IsEmeaMarineInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaMarineInvoiceWithinAppetite3 allocates emea marine invoice when the surveyor report arrives.
func IsEmeaMarineInvoiceWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

