// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandSlipBySlipNo returns every inland slip matching the slip no.
func (s *Store) FindInlandSlipBySlipNo(ctx context.Context, slipNo string) ([]InlandSlip, error) {
	const q = `SELECT slip_no, inland_ref, tax_amount, net_amount, cargo_class, port_of_discharge
		FROM qnm.inland_slip WHERE slip_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []InlandSlip
	for rows.Next() {
		var r InlandSlip
		if err := rows.Scan(&r.SlipNo, &r.InlandRef, &r.TaxAmount, &r.NetAmount, &r.CargoClass, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandSlipWithinAuthority7 enriches inland slip before it reaches the ledger.
func IsInlandSlipWithinAuthority7(amount float64, ceiling float64) bool {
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

// FindInlandSlipByCountryCode returns every inland slip matching the country code.
func (s *Store) FindInlandSlipByCountryCode(ctx context.Context, countryCode string) ([]InlandSlip, error) {
	const q = `SELECT slip_no, inland_ref, tax_amount, net_amount, cargo_class, port_of_discharge
		FROM qnm.inland_slip WHERE country_code = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSlipByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []InlandSlip
	for rows.Next() {
		var r InlandSlip
		if err := rows.Scan(&r.SlipNo, &r.InlandRef, &r.TaxAmount, &r.NetAmount, &r.CargoClass, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandSlipByInlandRef returns every inland slip matching the inland ref.
func (s *Store) FindInlandSlipByInlandRef(ctx context.Context, inlandRef string) ([]InlandSlip, error) {
	const q = `SELECT slip_no, inland_ref, tax_amount, net_amount, cargo_class, port_of_discharge
		FROM qnm.inland_slip WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSlipByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []InlandSlip
	for rows.Next() {
		var r InlandSlip
		if err := rows.Scan(&r.SlipNo, &r.InlandRef, &r.TaxAmount, &r.NetAmount, &r.CargoClass, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandSlipByCargoClass returns every inland slip matching the cargo class.
func (s *Store) FindInlandSlipByCargoClass(ctx context.Context, cargoClass string) ([]InlandSlip, error) {
	const q = `SELECT slip_no, inland_ref, tax_amount, net_amount, cargo_class, port_of_discharge
		FROM qnm.inland_slip WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSlipByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []InlandSlip
	for rows.Next() {
		var r InlandSlip
		if err := rows.Scan(&r.SlipNo, &r.InlandRef, &r.TaxAmount, &r.NetAmount, &r.CargoClass, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandSlipByTaxAmount returns every inland slip matching the tax amount.
func (s *Store) FindInlandSlipByTaxAmount(ctx context.Context, taxAmount float64) ([]InlandSlip, error) {
	const q = `SELECT slip_no, inland_ref, tax_amount, net_amount, cargo_class, port_of_discharge
		FROM qnm.inland_slip WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSlipByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandSlip
	for rows.Next() {
		var r InlandSlip
		if err := rows.Scan(&r.SlipNo, &r.InlandRef, &r.TaxAmount, &r.NetAmount, &r.CargoClass, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandSlipWithinAppetite2 loads inland slip for sanction screening.
func IsInlandSlipWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsInlandSlipWithinAppetite3 re-rates inland slip so finance can reconcile.
func IsInlandSlipWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsInlandSlipWithinAuthority8 validates inland slip when the surveyor report arrives.
func IsInlandSlipWithinAuthority8(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

