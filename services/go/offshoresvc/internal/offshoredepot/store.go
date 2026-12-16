// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoredepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreDepotByDepotNo returns every offshore depot matching the depot no.
func (s *Store) FindOffshoreDepotByDepotNo(ctx context.Context, depotNo string) ([]OffshoreDepot, error) {
	const q = `SELECT depot_no, offshore_ref, settlement_date, rate_pct, quantity, port_of_loading
		FROM qnm.offshore_depot WHERE depot_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDepot
	for rows.Next() {
		var r OffshoreDepot
		if err := rows.Scan(&r.DepotNo, &r.OffshoreRef, &r.SettlementDate, &r.RatePct, &r.Quantity, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreDepotWithinAuthority2 reports on offshore depot so finance can reconcile.
func IsOffshoreDepotWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindOffshoreDepotByPerilCode returns every offshore depot matching the peril code.
func (s *Store) FindOffshoreDepotByPerilCode(ctx context.Context, perilCode string) ([]OffshoreDepot, error) {
	const q = `SELECT depot_no, offshore_ref, settlement_date, rate_pct, quantity, port_of_loading
		FROM qnm.offshore_depot WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDepotByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDepot
	for rows.Next() {
		var r OffshoreDepot
		if err := rows.Scan(&r.DepotNo, &r.OffshoreRef, &r.SettlementDate, &r.RatePct, &r.Quantity, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreDepotWithinLimit archives offshore depot when the surveyor report arrives.
func IsOffshoreDepotWithinLimit(amount float64, ceiling float64) bool {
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

