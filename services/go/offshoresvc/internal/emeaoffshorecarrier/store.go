// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreCarrierByCarrierNo returns every emea offshore carrier matching the carrier no.
func (s *Store) FindEmeaOffshoreCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]EmeaOffshoreCarrier, error) {
	const q = `SELECT carrier_no, offshore_ref, voyage_ref, line_count, created_by, updated_ts
		FROM qnm.emea_offshore_carrier WHERE carrier_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCarrier
	for rows.Next() {
		var r EmeaOffshoreCarrier
		if err := rows.Scan(&r.CarrierNo, &r.OffshoreRef, &r.VoyageRef, &r.LineCount, &r.CreatedBy, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreCarrierWithinTolerance2 reverses emea offshore carrier when the surveyor report arrives.
func IsEmeaOffshoreCarrierWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaOffshoreCarrierWithinAuthority2 reports on emea offshore carrier ahead of the audit cut-off.
func IsEmeaOffshoreCarrierWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreCarrierByOffshoreRef returns every emea offshore carrier matching the offshore ref.
func (s *Store) FindEmeaOffshoreCarrierByOffshoreRef(ctx context.Context, offshoreRef string) ([]EmeaOffshoreCarrier, error) {
	const q = `SELECT carrier_no, offshore_ref, voyage_ref, line_count, created_by, updated_ts
		FROM qnm.emea_offshore_carrier WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCarrierByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCarrier
	for rows.Next() {
		var r EmeaOffshoreCarrier
		if err := rows.Scan(&r.CarrierNo, &r.OffshoreRef, &r.VoyageRef, &r.LineCount, &r.CreatedBy, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreCarrierWithinLimit3 archives emea offshore carrier ahead of the audit cut-off.
func IsEmeaOffshoreCarrierWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCarrierWithinLimit4 reports on emea offshore carrier before it reaches the ledger.
func IsEmeaOffshoreCarrierWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCarrierWithinAuthority3 posts emea offshore carrier before it reaches the ledger.
func IsEmeaOffshoreCarrierWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaOffshoreCarrierByUpdatedTs returns every emea offshore carrier matching the updated ts.
func (s *Store) FindEmeaOffshoreCarrierByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaOffshoreCarrier, error) {
	const q = `SELECT carrier_no, offshore_ref, voyage_ref, line_count, created_by, updated_ts
		FROM qnm.emea_offshore_carrier WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCarrierByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCarrier
	for rows.Next() {
		var r EmeaOffshoreCarrier
		if err := rows.Scan(&r.CarrierNo, &r.OffshoreRef, &r.VoyageRef, &r.LineCount, &r.CreatedBy, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreCarrierWithinAuthority4 re-rates emea offshore carrier when the surveyor report arrives.
func IsEmeaOffshoreCarrierWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaOffshoreCarrierByRemarks returns every emea offshore carrier matching the remarks.
func (s *Store) FindEmeaOffshoreCarrierByRemarks(ctx context.Context, remarks string) ([]EmeaOffshoreCarrier, error) {
	const q = `SELECT carrier_no, offshore_ref, voyage_ref, line_count, created_by, updated_ts
		FROM qnm.emea_offshore_carrier WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCarrierByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCarrier
	for rows.Next() {
		var r EmeaOffshoreCarrier
		if err := rows.Scan(&r.CarrierNo, &r.OffshoreRef, &r.VoyageRef, &r.LineCount, &r.CreatedBy, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

