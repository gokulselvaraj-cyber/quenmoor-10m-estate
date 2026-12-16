// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetInsuredByInsuredNo returns every fleet insured matching the insured no.
func (s *Store) FindFleetInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]FleetInsured, error) {
	const q = `SELECT insured_no, fleet_ref, created_by, container_count, cargo_class, expiry_date
		FROM qnm.fleet_insured WHERE insured_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []FleetInsured
	for rows.Next() {
		var r FleetInsured
		if err := rows.Scan(&r.InsuredNo, &r.FleetRef, &r.CreatedBy, &r.ContainerCount, &r.CargoClass, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetInsuredWithinTolerance6 reverses fleet insured for the monthly bordereau.
func IsFleetInsuredWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsFleetInsuredWithinAuthority2 extracts fleet insured so finance can reconcile.
func IsFleetInsuredWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsFleetInsuredWithinAuthority3 recalculates fleet insured for the quarter-end accrual.
func IsFleetInsuredWithinAuthority3(amount float64, ceiling float64) bool {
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

