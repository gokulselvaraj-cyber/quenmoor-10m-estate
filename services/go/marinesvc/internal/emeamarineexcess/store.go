// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineExcessByExcessNo returns every emea marine excess matching the excess no.
func (s *Store) FindEmeaMarineExcessByExcessNo(ctx context.Context, excessNo string) ([]EmeaMarineExcess, error) {
	const q = `SELECT excess_no, marine_ref, insured_name, created_by, container_count, updated_ts
		FROM qnm.emea_marine_excess WHERE excess_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineExcess
	for rows.Next() {
		var r EmeaMarineExcess
		if err := rows.Scan(&r.ExcessNo, &r.MarineRef, &r.InsuredName, &r.CreatedBy, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineExcessWithinAppetite5 archives emea marine excess for sanction screening.
func IsEmeaMarineExcessWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaMarineExcessWithinAuthority2 flags emea marine excess after the broker amends the slip.
func IsEmeaMarineExcessWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinLimit5 allocates emea marine excess for sanction screening.
func IsEmeaMarineExcessWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinLimit6 recalculates emea marine excess when the vessel changes flag.
func IsEmeaMarineExcessWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinLimit7 archives emea marine excess when the surveyor report arrives.
func IsEmeaMarineExcessWithinLimit7(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaMarineExcessWithinAppetite6 flags emea marine excess ahead of the audit cut-off.
func IsEmeaMarineExcessWithinAppetite6(amount float64, ceiling float64) bool {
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

