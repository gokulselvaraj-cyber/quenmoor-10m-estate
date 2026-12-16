// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac fleet reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacFleetReserveByReserveNo returns every apac fleet reserve matching the reserve no.
func (s *Store) FindApacFleetReserveByReserveNo(ctx context.Context, reserveNo string) ([]ApacFleetReserve, error) {
	const q = `SELECT reserve_no, fleet_ref, priority, updated_ts, tax_amount, deductible_amount
		FROM qnm.apac_fleet_reserve WHERE reserve_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetReserve
	for rows.Next() {
		var r ApacFleetReserve
		if err := rows.Scan(&r.ReserveNo, &r.FleetRef, &r.Priority, &r.UpdatedTs, &r.TaxAmount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetReserveWithinAppetite4 recalculates apac fleet reserve for the quarter-end accrual.
func IsApacFleetReserveWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacFleetReserveWithinLimit approves apac fleet reserve when the vessel changes flag.
func IsApacFleetReserveWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacFleetReserveWithinAppetite5 reports on apac fleet reserve for the quarter-end accrual.
func IsApacFleetReserveWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacFleetReserveWithinTolerance4 archives apac fleet reserve ahead of the audit cut-off.
func IsApacFleetReserveWithinTolerance4(amount float64, ceiling float64) bool {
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

