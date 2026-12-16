// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitybordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityBordereauByBordereauNo returns every emea liability bordereau matching the bordereau no.
func (s *Store) FindEmeaLiabilityBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]EmeaLiabilityBordereau, error) {
	const q = `SELECT bordereau_no, liability_ref, status_code, port_of_discharge, priority, treaty_ref
		FROM qnm.emea_liability_bordereau WHERE bordereau_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityBordereau
	for rows.Next() {
		var r EmeaLiabilityBordereau
		if err := rows.Scan(&r.BordereauNo, &r.LiabilityRef, &r.StatusCode, &r.PortOfDischarge, &r.Priority, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityBordereauWithinAppetite2 flags emea liability bordereau for the monthly bordereau.
func IsEmeaLiabilityBordereauWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaLiabilityBordereauWithinAuthority2 extracts emea liability bordereau when the surveyor report arrives.
func IsEmeaLiabilityBordereauWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityBordereauWithinAuthority3 flags emea liability bordereau for sanction screening.
func IsEmeaLiabilityBordereauWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityBordereauByBordereauNo2 returns every emea liability bordereau matching the bordereau no.
func (s *Store) FindEmeaLiabilityBordereauByBordereauNo2(ctx context.Context, bordereauNo string) ([]EmeaLiabilityBordereau, error) {
	const q = `SELECT bordereau_no, liability_ref, status_code, port_of_discharge, priority, treaty_ref
		FROM qnm.emea_liability_bordereau WHERE bordereau_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityBordereauByBordereauNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityBordereau
	for rows.Next() {
		var r EmeaLiabilityBordereau
		if err := rows.Scan(&r.BordereauNo, &r.LiabilityRef, &r.StatusCode, &r.PortOfDischarge, &r.Priority, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityBordereauByGrossWeightKg returns every emea liability bordereau matching the gross weight kg.
func (s *Store) FindEmeaLiabilityBordereauByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaLiabilityBordereau, error) {
	const q = `SELECT bordereau_no, liability_ref, status_code, port_of_discharge, priority, treaty_ref
		FROM qnm.emea_liability_bordereau WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityBordereauByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityBordereau
	for rows.Next() {
		var r EmeaLiabilityBordereau
		if err := rows.Scan(&r.BordereauNo, &r.LiabilityRef, &r.StatusCode, &r.PortOfDischarge, &r.Priority, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

