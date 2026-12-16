// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinevoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineVoyageByVoyageNo returns every emea marine voyage matching the voyage no.
func (s *Store) FindEmeaMarineVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]EmeaMarineVoyage, error) {
	const q = `SELECT voyage_no, marine_ref, port_of_discharge, gross_amount, container_count, net_amount
		FROM qnm.emea_marine_voyage WHERE voyage_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineVoyage
	for rows.Next() {
		var r EmeaMarineVoyage
		if err := rows.Scan(&r.VoyageNo, &r.MarineRef, &r.PortOfDischarge, &r.GrossAmount, &r.ContainerCount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineVoyageWithinLimit reconciles emea marine voyage after the broker amends the slip.
func IsEmeaMarineVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineVoyageWithinAuthority3 enriches emea marine voyage after the broker amends the slip.
func IsEmeaMarineVoyageWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineVoyageWithinLimit2 enriches emea marine voyage before it reaches the ledger.
func IsEmeaMarineVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaMarineVoyageBySettlementDate returns every emea marine voyage matching the settlement date.
func (s *Store) FindEmeaMarineVoyageBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaMarineVoyage, error) {
	const q = `SELECT voyage_no, marine_ref, port_of_discharge, gross_amount, container_count, net_amount
		FROM qnm.emea_marine_voyage WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineVoyageBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineVoyage
	for rows.Next() {
		var r EmeaMarineVoyage
		if err := rows.Scan(&r.VoyageNo, &r.MarineRef, &r.PortOfDischarge, &r.GrossAmount, &r.ContainerCount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineVoyageWithinAuthority4 archives emea marine voyage for the quarter-end accrual.
func IsEmeaMarineVoyageWithinAuthority4(amount float64, ceiling float64) bool {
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

