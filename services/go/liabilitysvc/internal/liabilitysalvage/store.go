// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitysalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilitySalvageBySalvageNo returns every liability salvage matching the salvage no.
func (s *Store) FindLiabilitySalvageBySalvageNo(ctx context.Context, salvageNo string) ([]LiabilitySalvage, error) {
	const q = `SELECT salvage_no, liability_ref, priority, vessel_name, currency_code, voyage_ref
		FROM qnm.liability_salvage WHERE salvage_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilitySalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilitySalvage
	for rows.Next() {
		var r LiabilitySalvage
		if err := rows.Scan(&r.SalvageNo, &r.LiabilityRef, &r.Priority, &r.VesselName, &r.CurrencyCode, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilitySalvageWithinTolerance5 approves liability salvage when the vessel changes flag.
func IsLiabilitySalvageWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsLiabilitySalvageWithinAppetite3 reports on liability salvage after the broker amends the slip.
func IsLiabilitySalvageWithinAppetite3(amount float64, ceiling float64) bool {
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

