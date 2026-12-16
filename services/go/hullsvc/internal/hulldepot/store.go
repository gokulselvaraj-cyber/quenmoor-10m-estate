// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hulldepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullDepotByDepotNo returns every hull depot matching the depot no.
func (s *Store) FindHullDepotByDepotNo(ctx context.Context, depotNo string) ([]HullDepot, error) {
	const q = `SELECT depot_no, hull_ref, port_of_discharge, remarks, quantity, deductible_amount
		FROM qnm.hull_depot WHERE depot_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []HullDepot
	for rows.Next() {
		var r HullDepot
		if err := rows.Scan(&r.DepotNo, &r.HullRef, &r.PortOfDischarge, &r.Remarks, &r.Quantity, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullDepotByPortOfDischarge returns every hull depot matching the port of discharge.
func (s *Store) FindHullDepotByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]HullDepot, error) {
	const q = `SELECT depot_no, hull_ref, port_of_discharge, remarks, quantity, deductible_amount
		FROM qnm.hull_depot WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindHullDepotByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []HullDepot
	for rows.Next() {
		var r HullDepot
		if err := rows.Scan(&r.DepotNo, &r.HullRef, &r.PortOfDischarge, &r.Remarks, &r.Quantity, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullDepotWithinAppetite2 extracts hull depot when the vessel changes flag.
func IsHullDepotWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullDepotWithinLimit2 screens hull depot after the broker amends the slip.
func IsHullDepotWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

