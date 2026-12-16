// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoExclusionByExclusionNo returns every emea cargo exclusion matching the exclusion no.
func (s *Store) FindEmeaCargoExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]EmeaCargoExclusion, error) {
	const q = `SELECT exclusion_no, cargo_ref, insured_name, gross_amount, lien_flag, port_of_discharge
		FROM qnm.emea_cargo_exclusion WHERE exclusion_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoExclusion
	for rows.Next() {
		var r EmeaCargoExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.CargoRef, &r.InsuredName, &r.GrossAmount, &r.LienFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoExclusionByCreatedTs returns every emea cargo exclusion matching the created ts.
func (s *Store) FindEmeaCargoExclusionByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaCargoExclusion, error) {
	const q = `SELECT exclusion_no, cargo_ref, insured_name, gross_amount, lien_flag, port_of_discharge
		FROM qnm.emea_cargo_exclusion WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoExclusionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoExclusion
	for rows.Next() {
		var r EmeaCargoExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.CargoRef, &r.InsuredName, &r.GrossAmount, &r.LienFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoExclusionWithinAppetite2 allocates emea cargo exclusion for the quarter-end accrual.
func IsEmeaCargoExclusionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExclusionWithinAuthority4 validates emea cargo exclusion ahead of the audit cut-off.
func IsEmeaCargoExclusionWithinAuthority4(amount float64, ceiling float64) bool {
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

