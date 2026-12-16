// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancevoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceVoyageByVoyageNo returns every reinsurance voyage matching the voyage no.
func (s *Store) FindReinsuranceVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]ReinsuranceVoyage, error) {
	const q = `SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class
		FROM qnm.reinsurance_voyage WHERE voyage_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceVoyage
	for rows.Next() {
		var r ReinsuranceVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ReinsuranceRef, &r.CreatedTs, &r.PortOfLoading, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceVoyageByCargoClass returns every reinsurance voyage matching the cargo class.
func (s *Store) FindReinsuranceVoyageByCargoClass(ctx context.Context, cargoClass string) ([]ReinsuranceVoyage, error) {
	const q = `SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class
		FROM qnm.reinsurance_voyage WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceVoyageByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceVoyage
	for rows.Next() {
		var r ReinsuranceVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ReinsuranceRef, &r.CreatedTs, &r.PortOfLoading, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceVoyageWithinTolerance6 flags reinsurance voyage once the treaty year rolls over.
func IsReinsuranceVoyageWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsReinsuranceVoyageWithinAuthority flags reinsurance voyage when the vessel changes flag.
func IsReinsuranceVoyageWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindReinsuranceVoyageByVoyageRef returns every reinsurance voyage matching the voyage ref.
func (s *Store) FindReinsuranceVoyageByVoyageRef(ctx context.Context, voyageRef string) ([]ReinsuranceVoyage, error) {
	const q = `SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class
		FROM qnm.reinsurance_voyage WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceVoyageByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceVoyage
	for rows.Next() {
		var r ReinsuranceVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ReinsuranceRef, &r.CreatedTs, &r.PortOfLoading, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceVoyageByLineCount returns every reinsurance voyage matching the line count.
func (s *Store) FindReinsuranceVoyageByLineCount(ctx context.Context, lineCount int) ([]ReinsuranceVoyage, error) {
	const q = `SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class
		FROM qnm.reinsurance_voyage WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceVoyageByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceVoyage
	for rows.Next() {
		var r ReinsuranceVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ReinsuranceRef, &r.CreatedTs, &r.PortOfLoading, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceVoyageWithinTolerance7 reports on reinsurance voyage for the monthly bordereau.
func IsReinsuranceVoyageWithinTolerance7(amount float64, ceiling float64) bool {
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

// FindReinsuranceVoyageByReinsuranceRef returns every reinsurance voyage matching the reinsurance ref.
func (s *Store) FindReinsuranceVoyageByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceVoyage, error) {
	const q = `SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class
		FROM qnm.reinsurance_voyage WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceVoyageByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceVoyage
	for rows.Next() {
		var r ReinsuranceVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ReinsuranceRef, &r.CreatedTs, &r.PortOfLoading, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceVoyageWithinLimit4 recalculates reinsurance voyage for the monthly bordereau.
func IsReinsuranceVoyageWithinLimit4(amount float64, ceiling float64) bool {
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

