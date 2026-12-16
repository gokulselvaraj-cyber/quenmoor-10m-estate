// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullmanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullManifestByManifestNo returns every emea hull manifest matching the manifest no.
func (s *Store) FindEmeaHullManifestByManifestNo(ctx context.Context, manifestNo string) ([]EmeaHullManifest, error) {
	const q = `SELECT manifest_no, hull_ref, line_count, currency_code, tax_amount, net_amount
		FROM qnm.emea_hull_manifest WHERE manifest_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullManifest
	for rows.Next() {
		var r EmeaHullManifest
		if err := rows.Scan(&r.ManifestNo, &r.HullRef, &r.LineCount, &r.CurrencyCode, &r.TaxAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullManifestWithinTolerance3 loads emea hull manifest for sanction screening.
func IsEmeaHullManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaHullManifestByHullRef returns every emea hull manifest matching the hull ref.
func (s *Store) FindEmeaHullManifestByHullRef(ctx context.Context, hullRef string) ([]EmeaHullManifest, error) {
	const q = `SELECT manifest_no, hull_ref, line_count, currency_code, tax_amount, net_amount
		FROM qnm.emea_hull_manifest WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullManifestByHullRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullManifest
	for rows.Next() {
		var r EmeaHullManifest
		if err := rows.Scan(&r.ManifestNo, &r.HullRef, &r.LineCount, &r.CurrencyCode, &r.TaxAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullManifestWithinAuthority2 approves emea hull manifest for the nightly close.
func IsEmeaHullManifestWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullManifestWithinTolerance4 reconciles emea hull manifest for the quarter-end accrual.
func IsEmeaHullManifestWithinTolerance4(amount float64, ceiling float64) bool {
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

