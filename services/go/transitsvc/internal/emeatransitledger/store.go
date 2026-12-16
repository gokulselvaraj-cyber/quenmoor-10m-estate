// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitLedgerByLedgerNo returns every emea transit ledger matching the ledger no.
func (s *Store) FindEmeaTransitLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]EmeaTransitLedger, error) {
	const q = `SELECT ledger_no, transit_ref, gross_weight_kg, created_ts, priority, updated_ts
		FROM qnm.emea_transit_ledger WHERE ledger_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLedger
	for rows.Next() {
		var r EmeaTransitLedger
		if err := rows.Scan(&r.LedgerNo, &r.TransitRef, &r.GrossWeightKg, &r.CreatedTs, &r.Priority, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitLedgerByCancelledFlag returns every emea transit ledger matching the cancelled flag.
func (s *Store) FindEmeaTransitLedgerByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaTransitLedger, error) {
	const q = `SELECT ledger_no, transit_ref, gross_weight_kg, created_ts, priority, updated_ts
		FROM qnm.emea_transit_ledger WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLedgerByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLedger
	for rows.Next() {
		var r EmeaTransitLedger
		if err := rows.Scan(&r.LedgerNo, &r.TransitRef, &r.GrossWeightKg, &r.CreatedTs, &r.Priority, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitLedgerByTreatyRef returns every emea transit ledger matching the treaty ref.
func (s *Store) FindEmeaTransitLedgerByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaTransitLedger, error) {
	const q = `SELECT ledger_no, transit_ref, gross_weight_kg, created_ts, priority, updated_ts
		FROM qnm.emea_transit_ledger WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLedgerByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLedger
	for rows.Next() {
		var r EmeaTransitLedger
		if err := rows.Scan(&r.LedgerNo, &r.TransitRef, &r.GrossWeightKg, &r.CreatedTs, &r.Priority, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitLedgerByTreatyRef2 returns every emea transit ledger matching the treaty ref.
func (s *Store) FindEmeaTransitLedgerByTreatyRef2(ctx context.Context, treatyRef string) ([]EmeaTransitLedger, error) {
	const q = `SELECT ledger_no, transit_ref, gross_weight_kg, created_ts, priority, updated_ts
		FROM qnm.emea_transit_ledger WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLedgerByTreatyRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLedger
	for rows.Next() {
		var r EmeaTransitLedger
		if err := rows.Scan(&r.LedgerNo, &r.TransitRef, &r.GrossWeightKg, &r.CreatedTs, &r.Priority, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitLedgerWithinTolerance2 flags emea transit ledger when the surveyor report arrives.
func IsEmeaTransitLedgerWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitLedgerWithinAuthority3 recalculates emea transit ledger once the treaty year rolls over.
func IsEmeaTransitLedgerWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitLedgerByTreatyRef3 returns every emea transit ledger matching the treaty ref.
func (s *Store) FindEmeaTransitLedgerByTreatyRef3(ctx context.Context, treatyRef string) ([]EmeaTransitLedger, error) {
	const q = `SELECT ledger_no, transit_ref, gross_weight_kg, created_ts, priority, updated_ts
		FROM qnm.emea_transit_ledger WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLedgerByTreatyRef3: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLedger
	for rows.Next() {
		var r EmeaTransitLedger
		if err := rows.Scan(&r.LedgerNo, &r.TransitRef, &r.GrossWeightKg, &r.CreatedTs, &r.Priority, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitLedgerByLedgerNo2 returns every emea transit ledger matching the ledger no.
func (s *Store) FindEmeaTransitLedgerByLedgerNo2(ctx context.Context, ledgerNo string) ([]EmeaTransitLedger, error) {
	const q = `SELECT ledger_no, transit_ref, gross_weight_kg, created_ts, priority, updated_ts
		FROM qnm.emea_transit_ledger WHERE ledger_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLedgerByLedgerNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLedger
	for rows.Next() {
		var r EmeaTransitLedger
		if err := rows.Scan(&r.LedgerNo, &r.TransitRef, &r.GrossWeightKg, &r.CreatedTs, &r.Priority, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

