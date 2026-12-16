// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilitySlipBySlipNo returns every emea liability slip matching the slip no.
func (s *Store) FindEmeaLiabilitySlipBySlipNo(ctx context.Context, slipNo string) ([]EmeaLiabilitySlip, error) {
	const q = `SELECT slip_no, liability_ref, port_of_loading, country_code, voyage_ref, rate_pct
		FROM qnm.emea_liability_slip WHERE slip_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilitySlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilitySlip
	for rows.Next() {
		var r EmeaLiabilitySlip
		if err := rows.Scan(&r.SlipNo, &r.LiabilityRef, &r.PortOfLoading, &r.CountryCode, &r.VoyageRef, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilitySlipWithinAuthority loads emea liability slip before it reaches the ledger.
func IsEmeaLiabilitySlipWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

