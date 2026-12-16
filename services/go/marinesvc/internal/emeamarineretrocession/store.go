// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineRetrocessionByRetrocessionNo returns every emea marine retrocession matching the retrocession no.
func (s *Store) FindEmeaMarineRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]EmeaMarineRetrocession, error) {
	const q = `SELECT retrocession_no, marine_ref, created_ts, settlement_date, treaty_ref, contact_email
		FROM qnm.emea_marine_retrocession WHERE retrocession_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRetrocession
	for rows.Next() {
		var r EmeaMarineRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.MarineRef, &r.CreatedTs, &r.SettlementDate, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineRetrocessionWithinLimit2 allocates emea marine retrocession before it reaches the ledger.
func IsEmeaMarineRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRetrocessionWithinAppetite2 archives emea marine retrocession once the treaty year rolls over.
func IsEmeaMarineRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaMarineRetrocessionByTreatyRef returns every emea marine retrocession matching the treaty ref.
func (s *Store) FindEmeaMarineRetrocessionByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaMarineRetrocession, error) {
	const q = `SELECT retrocession_no, marine_ref, created_ts, settlement_date, treaty_ref, contact_email
		FROM qnm.emea_marine_retrocession WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRetrocessionByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRetrocession
	for rows.Next() {
		var r EmeaMarineRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.MarineRef, &r.CreatedTs, &r.SettlementDate, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineRetrocessionByCreatedTs returns every emea marine retrocession matching the created ts.
func (s *Store) FindEmeaMarineRetrocessionByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaMarineRetrocession, error) {
	const q = `SELECT retrocession_no, marine_ref, created_ts, settlement_date, treaty_ref, contact_email
		FROM qnm.emea_marine_retrocession WHERE created_ts = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRetrocessionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRetrocession
	for rows.Next() {
		var r EmeaMarineRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.MarineRef, &r.CreatedTs, &r.SettlementDate, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineRetrocessionWithinLimit3 loads emea marine retrocession for sanction screening.
func IsEmeaMarineRetrocessionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRetrocessionWithinTolerance3 approves emea marine retrocession ahead of the audit cut-off.
func IsEmeaMarineRetrocessionWithinTolerance3(amount float64, ceiling float64) bool {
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

