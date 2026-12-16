// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandsalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandSalvageBySalvageNo returns every emea inland salvage matching the salvage no.
func (s *Store) FindEmeaInlandSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]EmeaInlandSalvage, error) {
	const q = `SELECT salvage_no, inland_ref, port_of_discharge, created_ts, rate_pct, effective_date
		FROM qnm.emea_inland_salvage WHERE salvage_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSalvage
	for rows.Next() {
		var r EmeaInlandSalvage
		if err := rows.Scan(&r.SalvageNo, &r.InlandRef, &r.PortOfDischarge, &r.CreatedTs, &r.RatePct, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandSalvageWithinAppetite4 reverses emea inland salvage for the nightly close.
func IsEmeaInlandSalvageWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaInlandSalvageByBrokerRef returns every emea inland salvage matching the broker ref.
func (s *Store) FindEmeaInlandSalvageByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaInlandSalvage, error) {
	const q = `SELECT salvage_no, inland_ref, port_of_discharge, created_ts, rate_pct, effective_date
		FROM qnm.emea_inland_salvage WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSalvageByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSalvage
	for rows.Next() {
		var r EmeaInlandSalvage
		if err := rows.Scan(&r.SalvageNo, &r.InlandRef, &r.PortOfDischarge, &r.CreatedTs, &r.RatePct, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

