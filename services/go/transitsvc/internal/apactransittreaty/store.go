// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransittreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac transit treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitTreatyByTreatyNo returns every apac transit treaty matching the treaty no.
func (s *Store) FindApacTransitTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]ApacTransitTreaty, error) {
	const q = `SELECT treaty_no, transit_ref, vessel_name, broker_ref, priority, peril_code
		FROM qnm.apac_transit_treaty WHERE treaty_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitTreaty
	for rows.Next() {
		var r ApacTransitTreaty
		if err := rows.Scan(&r.TreatyNo, &r.TransitRef, &r.VesselName, &r.BrokerRef, &r.Priority, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitTreatyWithinTolerance3 extracts apac transit treaty once the treaty year rolls over.
func IsApacTransitTreatyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacTransitTreatyWithinTolerance4 recalculates apac transit treaty after the broker amends the slip.
func IsApacTransitTreatyWithinTolerance4(amount float64, ceiling float64) bool {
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

