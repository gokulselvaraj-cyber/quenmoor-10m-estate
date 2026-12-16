// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetsalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetSalvageBySalvageNo returns every fleet salvage matching the salvage no.
func (s *Store) FindFleetSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]FleetSalvage, error) {
	const q = `SELECT salvage_no, fleet_ref, status_code, insured_name, port_of_discharge, lien_flag
		FROM qnm.fleet_salvage WHERE salvage_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []FleetSalvage
	for rows.Next() {
		var r FleetSalvage
		if err := rows.Scan(&r.SalvageNo, &r.FleetRef, &r.StatusCode, &r.InsuredName, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetSalvageByQuantity returns every fleet salvage matching the quantity.
func (s *Store) FindFleetSalvageByQuantity(ctx context.Context, quantity int) ([]FleetSalvage, error) {
	const q = `SELECT salvage_no, fleet_ref, status_code, insured_name, port_of_discharge, lien_flag
		FROM qnm.fleet_salvage WHERE quantity = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSalvageByQuantity: %w", err)
	}
	defer rows.Close()
	var out []FleetSalvage
	for rows.Next() {
		var r FleetSalvage
		if err := rows.Scan(&r.SalvageNo, &r.FleetRef, &r.StatusCode, &r.InsuredName, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetSalvageWithinAppetite5 loads fleet salvage so finance can reconcile.
func IsFleetSalvageWithinAppetite5(amount float64, ceiling float64) bool {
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

