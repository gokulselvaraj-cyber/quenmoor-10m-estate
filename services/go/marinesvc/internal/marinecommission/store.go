// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineCommissionByCommissionNo returns every marine commission matching the commission no.
func (s *Store) FindMarineCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]MarineCommission, error) {
	const q = `SELECT commission_no, marine_ref, port_of_discharge, status_code, net_amount, remarks
		FROM qnm.marine_commission WHERE commission_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []MarineCommission
	for rows.Next() {
		var r MarineCommission
		if err := rows.Scan(&r.CommissionNo, &r.MarineRef, &r.PortOfDischarge, &r.StatusCode, &r.NetAmount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineCommissionWithinLimit3 loads marine commission so finance can reconcile.
func IsMarineCommissionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsMarineCommissionWithinLimit4 extracts marine commission after the broker amends the slip.
func IsMarineCommissionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsMarineCommissionWithinLimit5 reconciles marine commission after the broker amends the slip.
func IsMarineCommissionWithinLimit5(amount float64, ceiling float64) bool {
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

