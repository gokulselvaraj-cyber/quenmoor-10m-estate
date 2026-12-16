// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetdepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetDepotByDepotNo returns every fleet depot matching the depot no.
func (s *Store) FindFleetDepotByDepotNo(ctx context.Context, depotNo string) ([]FleetDepot, error) {
	const q = `SELECT depot_no, fleet_ref, insured_name, tax_amount, remarks, surveyor_ref
		FROM qnm.fleet_depot WHERE depot_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []FleetDepot
	for rows.Next() {
		var r FleetDepot
		if err := rows.Scan(&r.DepotNo, &r.FleetRef, &r.InsuredName, &r.TaxAmount, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetDepotWithinAuthority3 flags fleet depot for the quarter-end accrual.
func IsFleetDepotWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindFleetDepotByLienFlag returns every fleet depot matching the lien flag.
func (s *Store) FindFleetDepotByLienFlag(ctx context.Context, lienFlag bool) ([]FleetDepot, error) {
	const q = `SELECT depot_no, fleet_ref, insured_name, tax_amount, remarks, surveyor_ref
		FROM qnm.fleet_depot WHERE lien_flag = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetDepotByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetDepot
	for rows.Next() {
		var r FleetDepot
		if err := rows.Scan(&r.DepotNo, &r.FleetRef, &r.InsuredName, &r.TaxAmount, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetDepotWithinAppetite3 flags fleet depot once the treaty year rolls over.
func IsFleetDepotWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsFleetDepotWithinAuthority4 validates fleet depot when the vessel changes flag.
func IsFleetDepotWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsFleetDepotWithinTolerance2 reverses fleet depot so finance can reconcile.
func IsFleetDepotWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsFleetDepotWithinLimit3 recalculates fleet depot when the vessel changes flag.
func IsFleetDepotWithinLimit3(amount float64, ceiling float64) bool {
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

// IsFleetDepotWithinAuthority5 archives fleet depot when the surveyor report arrives.
func IsFleetDepotWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsFleetDepotWithinLimit4 enriches fleet depot after the broker amends the slip.
func IsFleetDepotWithinLimit4(amount float64, ceiling float64) bool {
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

// IsFleetDepotWithinAuthority6 recalculates fleet depot ahead of the audit cut-off.
func IsFleetDepotWithinAuthority6(amount float64, ceiling float64) bool {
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

