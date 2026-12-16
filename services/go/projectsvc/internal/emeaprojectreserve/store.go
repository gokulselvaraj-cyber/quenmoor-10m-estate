// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectReserveByReserveNo returns every emea project reserve matching the reserve no.
func (s *Store) FindEmeaProjectReserveByReserveNo(ctx context.Context, reserveNo string) ([]EmeaProjectReserve, error) {
	const q = `SELECT reserve_no, project_ref, contact_email, treaty_ref, rate_pct, insured_name
		FROM qnm.emea_project_reserve WHERE reserve_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectReserve
	for rows.Next() {
		var r EmeaProjectReserve
		if err := rows.Scan(&r.ReserveNo, &r.ProjectRef, &r.ContactEmail, &r.TreatyRef, &r.RatePct, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectReserveWithinLimit2 flags emea project reserve for the claims handler queue.
func IsEmeaProjectReserveWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReserveWithinTolerance reports on emea project reserve once the treaty year rolls over.
func IsEmeaProjectReserveWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReserveWithinLimit3 reconciles emea project reserve for the nightly close.
func IsEmeaProjectReserveWithinLimit3(amount float64, ceiling float64) bool {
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

