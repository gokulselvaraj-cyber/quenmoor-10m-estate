// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineCancellationByCancellationNo returns every marine cancellation matching the cancellation no.
func (s *Store) FindMarineCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]MarineCancellation, error) {
	const q = `SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class
		FROM qnm.marine_cancellation WHERE cancellation_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []MarineCancellation
	for rows.Next() {
		var r MarineCancellation
		if err := rows.Scan(&r.CancellationNo, &r.MarineRef, &r.InsuredName, &r.ApprovedFlag, &r.VoyageRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineCancellationWithinAppetite approves marine cancellation when the vessel changes flag.
func IsMarineCancellationWithinAppetite(amount float64, ceiling float64) bool {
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

// FindMarineCancellationByVoyageRef returns every marine cancellation matching the voyage ref.
func (s *Store) FindMarineCancellationByVoyageRef(ctx context.Context, voyageRef string) ([]MarineCancellation, error) {
	const q = `SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class
		FROM qnm.marine_cancellation WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCancellationByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []MarineCancellation
	for rows.Next() {
		var r MarineCancellation
		if err := rows.Scan(&r.CancellationNo, &r.MarineRef, &r.InsuredName, &r.ApprovedFlag, &r.VoyageRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineCancellationWithinAppetite2 loads marine cancellation when the surveyor report arrives.
func IsMarineCancellationWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsMarineCancellationWithinAuthority enriches marine cancellation for the quarter-end accrual.
func IsMarineCancellationWithinAuthority(amount float64, ceiling float64) bool {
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

// FindMarineCancellationByInsuredName returns every marine cancellation matching the insured name.
func (s *Store) FindMarineCancellationByInsuredName(ctx context.Context, insuredName string) ([]MarineCancellation, error) {
	const q = `SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class
		FROM qnm.marine_cancellation WHERE insured_name = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCancellationByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []MarineCancellation
	for rows.Next() {
		var r MarineCancellation
		if err := rows.Scan(&r.CancellationNo, &r.MarineRef, &r.InsuredName, &r.ApprovedFlag, &r.VoyageRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

