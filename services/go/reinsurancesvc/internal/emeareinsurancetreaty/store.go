// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancetreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceTreatyByTreatyNo returns every emea reinsurance treaty matching the treaty no.
func (s *Store) FindEmeaReinsuranceTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]EmeaReinsuranceTreaty, error) {
	const q = `SELECT treaty_no, reinsurance_ref, approved_flag, updated_ts, effective_date, status_code
		FROM qnm.emea_reinsurance_treaty WHERE treaty_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceTreaty
	for rows.Next() {
		var r EmeaReinsuranceTreaty
		if err := rows.Scan(&r.TreatyNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.UpdatedTs, &r.EffectiveDate, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceTreatyWithinAuthority3 archives emea reinsurance treaty for the quarter-end accrual.
func IsEmeaReinsuranceTreatyWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceTreatyWithinAppetite recalculates emea reinsurance treaty so finance can reconcile.
func IsEmeaReinsuranceTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

