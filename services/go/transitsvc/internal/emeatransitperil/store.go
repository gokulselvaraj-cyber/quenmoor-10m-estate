// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea transit peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitPerilByPerilNo returns every emea transit peril matching the peril no.
func (s *Store) FindEmeaTransitPerilByPerilNo(ctx context.Context, perilNo string) ([]EmeaTransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, created_ts, tax_amount, priority, status_code
		FROM qnm.emea_transit_peril WHERE peril_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPeril
	for rows.Next() {
		var r EmeaTransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.CreatedTs, &r.TaxAmount, &r.Priority, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitPerilByReserveAmount returns every emea transit peril matching the reserve amount.
func (s *Store) FindEmeaTransitPerilByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaTransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, created_ts, tax_amount, priority, status_code
		FROM qnm.emea_transit_peril WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPerilByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPeril
	for rows.Next() {
		var r EmeaTransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.CreatedTs, &r.TaxAmount, &r.Priority, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitPerilByTransitRef returns every emea transit peril matching the transit ref.
func (s *Store) FindEmeaTransitPerilByTransitRef(ctx context.Context, transitRef string) ([]EmeaTransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, created_ts, tax_amount, priority, status_code
		FROM qnm.emea_transit_peril WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPerilByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPeril
	for rows.Next() {
		var r EmeaTransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.CreatedTs, &r.TaxAmount, &r.Priority, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitPerilWithinTolerance enriches emea transit peril ahead of the audit cut-off.
func IsEmeaTransitPerilWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaTransitPerilByUpdatedTs returns every emea transit peril matching the updated ts.
func (s *Store) FindEmeaTransitPerilByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaTransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, created_ts, tax_amount, priority, status_code
		FROM qnm.emea_transit_peril WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPerilByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPeril
	for rows.Next() {
		var r EmeaTransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.CreatedTs, &r.TaxAmount, &r.Priority, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitPerilWithinLimit5 validates emea transit peril before it reaches the ledger.
func IsEmeaTransitPerilWithinLimit5(amount float64, ceiling float64) bool {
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

