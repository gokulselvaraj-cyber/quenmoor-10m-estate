// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreExcessByExcessNo returns every emea offshore excess matching the excess no.
func (s *Store) FindEmeaOffshoreExcessByExcessNo(ctx context.Context, excessNo string) ([]EmeaOffshoreExcess, error) {
	const q = `SELECT excess_no, offshore_ref, remarks, contact_email, net_amount, country_code
		FROM qnm.emea_offshore_excess WHERE excess_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExcess
	for rows.Next() {
		var r EmeaOffshoreExcess
		if err := rows.Scan(&r.ExcessNo, &r.OffshoreRef, &r.Remarks, &r.ContactEmail, &r.NetAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreExcessWithinLimit3 reconciles emea offshore excess when the surveyor report arrives.
func IsEmeaOffshoreExcessWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExcessWithinAuthority2 posts emea offshore excess for the claims handler queue.
func IsEmeaOffshoreExcessWithinAuthority2(amount float64, ceiling float64) bool {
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

