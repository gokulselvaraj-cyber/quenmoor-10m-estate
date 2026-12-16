// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulllineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullLineslipByLineslipNo returns every emea hull lineslip matching the lineslip no.
func (s *Store) FindEmeaHullLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]EmeaHullLineslip, error) {
	const q = `SELECT lineslip_no, hull_ref, gross_weight_kg, expiry_date, insured_name, contact_email
		FROM qnm.emea_hull_lineslip WHERE lineslip_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullLineslip
	for rows.Next() {
		var r EmeaHullLineslip
		if err := rows.Scan(&r.LineslipNo, &r.HullRef, &r.GrossWeightKg, &r.ExpiryDate, &r.InsuredName, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullLineslipByContactEmail returns every emea hull lineslip matching the contact email.
func (s *Store) FindEmeaHullLineslipByContactEmail(ctx context.Context, contactEmail string) ([]EmeaHullLineslip, error) {
	const q = `SELECT lineslip_no, hull_ref, gross_weight_kg, expiry_date, insured_name, contact_email
		FROM qnm.emea_hull_lineslip WHERE contact_email = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullLineslipByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullLineslip
	for rows.Next() {
		var r EmeaHullLineslip
		if err := rows.Scan(&r.LineslipNo, &r.HullRef, &r.GrossWeightKg, &r.ExpiryDate, &r.InsuredName, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullLineslipWithinTolerance3 recalculates emea hull lineslip when the surveyor report arrives.
func IsEmeaHullLineslipWithinTolerance3(amount float64, ceiling float64) bool {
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

