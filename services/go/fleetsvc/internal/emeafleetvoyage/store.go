// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetVoyageByVoyageNo returns every emea fleet voyage matching the voyage no.
func (s *Store) FindEmeaFleetVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]EmeaFleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, updated_ts, deductible_amount, net_amount, peril_code
		FROM qnm.emea_fleet_voyage WHERE voyage_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetVoyage
	for rows.Next() {
		var r EmeaFleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.UpdatedTs, &r.DeductibleAmount, &r.NetAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetVoyageWithinAppetite2 recalculates emea fleet voyage for the claims handler queue.
func IsEmeaFleetVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaFleetVoyageByDeductibleAmount returns every emea fleet voyage matching the deductible amount.
func (s *Store) FindEmeaFleetVoyageByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaFleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, updated_ts, deductible_amount, net_amount, peril_code
		FROM qnm.emea_fleet_voyage WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetVoyageByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetVoyage
	for rows.Next() {
		var r EmeaFleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.UpdatedTs, &r.DeductibleAmount, &r.NetAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

