// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineRetrocessionByRetrocessionNo returns every marine retrocession matching the retrocession no.
func (s *Store) FindMarineRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]MarineRetrocession, error) {
	const q = `SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date
		FROM qnm.marine_retrocession WHERE retrocession_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []MarineRetrocession
	for rows.Next() {
		var r MarineRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.MarineRef, &r.TreatyRef, &r.InsuredName, &r.LienFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineRetrocessionWithinAuthority2 reconciles marine retrocession for the claims handler queue.
func IsMarineRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindMarineRetrocessionByRetrocessionNo2 returns every marine retrocession matching the retrocession no.
func (s *Store) FindMarineRetrocessionByRetrocessionNo2(ctx context.Context, retrocessionNo string) ([]MarineRetrocession, error) {
	const q = `SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date
		FROM qnm.marine_retrocession WHERE retrocession_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRetrocessionByRetrocessionNo2: %w", err)
	}
	defer rows.Close()
	var out []MarineRetrocession
	for rows.Next() {
		var r MarineRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.MarineRef, &r.TreatyRef, &r.InsuredName, &r.LienFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineRetrocessionByRemarks returns every marine retrocession matching the remarks.
func (s *Store) FindMarineRetrocessionByRemarks(ctx context.Context, remarks string) ([]MarineRetrocession, error) {
	const q = `SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date
		FROM qnm.marine_retrocession WHERE remarks = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRetrocessionByRemarks: %w", err)
	}
	defer rows.Close()
	var out []MarineRetrocession
	for rows.Next() {
		var r MarineRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.MarineRef, &r.TreatyRef, &r.InsuredName, &r.LienFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineRetrocessionWithinAuthority3 flags marine retrocession when the vessel changes flag.
func IsMarineRetrocessionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsMarineRetrocessionWithinTolerance2 posts marine retrocession for the claims handler queue.
func IsMarineRetrocessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineRetrocessionWithinTolerance3 recalculates marine retrocession for sanction screening.
func IsMarineRetrocessionWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindMarineRetrocessionByCreatedBy returns every marine retrocession matching the created by.
func (s *Store) FindMarineRetrocessionByCreatedBy(ctx context.Context, createdBy string) ([]MarineRetrocession, error) {
	const q = `SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date
		FROM qnm.marine_retrocession WHERE created_by = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRetrocessionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []MarineRetrocession
	for rows.Next() {
		var r MarineRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.MarineRef, &r.TreatyRef, &r.InsuredName, &r.LienFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

