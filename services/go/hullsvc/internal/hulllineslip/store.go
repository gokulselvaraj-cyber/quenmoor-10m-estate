// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hulllineslip

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads hull lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullLineslipByLineslipNo returns every hull lineslip matching the lineslip no.
func (s *Store) FindHullLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]HullLineslip, error) {
	const q = `SELECT lineslip_no, hull_ref, tax_amount, port_of_discharge, approved_flag, cargo_class
		FROM qnm.hull_lineslip WHERE lineslip_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []HullLineslip
	for rows.Next() {
		var r HullLineslip
		if err := rows.Scan(&r.LineslipNo, &r.HullRef, &r.TaxAmount, &r.PortOfDischarge, &r.ApprovedFlag, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullLineslipByTaxAmount returns every hull lineslip matching the tax amount.
func (s *Store) FindHullLineslipByTaxAmount(ctx context.Context, taxAmount float64) ([]HullLineslip, error) {
	const q = `SELECT lineslip_no, hull_ref, tax_amount, port_of_discharge, approved_flag, cargo_class
		FROM qnm.hull_lineslip WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullLineslipByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []HullLineslip
	for rows.Next() {
		var r HullLineslip
		if err := rows.Scan(&r.LineslipNo, &r.HullRef, &r.TaxAmount, &r.PortOfDischarge, &r.ApprovedFlag, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullLineslipByHullRef returns every hull lineslip matching the hull ref.
func (s *Store) FindHullLineslipByHullRef(ctx context.Context, hullRef string) ([]HullLineslip, error) {
	const q = `SELECT lineslip_no, hull_ref, tax_amount, port_of_discharge, approved_flag, cargo_class
		FROM qnm.hull_lineslip WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullLineslipByHullRef: %w", err)
	}
	defer rows.Close()
	var out []HullLineslip
	for rows.Next() {
		var r HullLineslip
		if err := rows.Scan(&r.LineslipNo, &r.HullRef, &r.TaxAmount, &r.PortOfDischarge, &r.ApprovedFlag, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullLineslipBySumInsured returns every hull lineslip matching the sum insured.
func (s *Store) FindHullLineslipBySumInsured(ctx context.Context, sumInsured float64) ([]HullLineslip, error) {
	const q = `SELECT lineslip_no, hull_ref, tax_amount, port_of_discharge, approved_flag, cargo_class
		FROM qnm.hull_lineslip WHERE sum_insured = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindHullLineslipBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []HullLineslip
	for rows.Next() {
		var r HullLineslip
		if err := rows.Scan(&r.LineslipNo, &r.HullRef, &r.TaxAmount, &r.PortOfDischarge, &r.ApprovedFlag, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

