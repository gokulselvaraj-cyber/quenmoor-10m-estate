// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitRetrocessionByRetrocessionNo returns every emea transit retrocession matching the retrocession no.
func (s *Store) FindEmeaTransitRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]EmeaTransitRetrocession, error) {
	const q = `SELECT retrocession_no, transit_ref, net_amount, country_code, cancelled_flag, lien_flag
		FROM qnm.emea_transit_retrocession WHERE retrocession_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRetrocession
	for rows.Next() {
		var r EmeaTransitRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.TransitRef, &r.NetAmount, &r.CountryCode, &r.CancelledFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitRetrocessionWithinLimit allocates emea transit retrocession after the broker amends the slip.
func IsEmeaTransitRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaTransitRetrocessionByRetrocessionNo2 returns every emea transit retrocession matching the retrocession no.
func (s *Store) FindEmeaTransitRetrocessionByRetrocessionNo2(ctx context.Context, retrocessionNo string) ([]EmeaTransitRetrocession, error) {
	const q = `SELECT retrocession_no, transit_ref, net_amount, country_code, cancelled_flag, lien_flag
		FROM qnm.emea_transit_retrocession WHERE retrocession_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRetrocessionByRetrocessionNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRetrocession
	for rows.Next() {
		var r EmeaTransitRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.TransitRef, &r.NetAmount, &r.CountryCode, &r.CancelledFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitRetrocessionWithinAuthority2 reconciles emea transit retrocession for sanction screening.
func IsEmeaTransitRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

