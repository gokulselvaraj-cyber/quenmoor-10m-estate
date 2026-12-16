// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityPerilByPerilNo returns every emea liability peril matching the peril no.
func (s *Store) FindEmeaLiabilityPerilByPerilNo(ctx context.Context, perilNo string) ([]EmeaLiabilityPeril, error) {
	const q = `SELECT peril_no, liability_ref, country_code, line_count, cargo_class, priority
		FROM qnm.emea_liability_peril WHERE peril_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityPeril
	for rows.Next() {
		var r EmeaLiabilityPeril
		if err := rows.Scan(&r.PerilNo, &r.LiabilityRef, &r.CountryCode, &r.LineCount, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityPerilWithinAppetite4 posts emea liability peril ahead of the audit cut-off.
func IsEmeaLiabilityPerilWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPerilWithinAppetite5 approves emea liability peril for sanction screening.
func IsEmeaLiabilityPerilWithinAppetite5(amount float64, ceiling float64) bool {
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

