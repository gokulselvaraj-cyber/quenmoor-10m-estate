// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitmanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitManifestByManifestNo returns every transit manifest matching the manifest no.
func (s *Store) FindTransitManifestByManifestNo(ctx context.Context, manifestNo string) ([]TransitManifest, error) {
	const q = `SELECT manifest_no, transit_ref, expiry_date, priority, container_count, deductible_amount
		FROM qnm.transit_manifest WHERE manifest_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []TransitManifest
	for rows.Next() {
		var r TransitManifest
		if err := rows.Scan(&r.ManifestNo, &r.TransitRef, &r.ExpiryDate, &r.Priority, &r.ContainerCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitManifestByCancelledFlag returns every transit manifest matching the cancelled flag.
func (s *Store) FindTransitManifestByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]TransitManifest, error) {
	const q = `SELECT manifest_no, transit_ref, expiry_date, priority, container_count, deductible_amount
		FROM qnm.transit_manifest WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindTransitManifestByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []TransitManifest
	for rows.Next() {
		var r TransitManifest
		if err := rows.Scan(&r.ManifestNo, &r.TransitRef, &r.ExpiryDate, &r.Priority, &r.ContainerCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitManifestWithinLimit3 extracts transit manifest before it reaches the ledger.
func IsTransitManifestWithinLimit3(amount float64, ceiling float64) bool {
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

// IsTransitManifestWithinAppetite2 reconciles transit manifest so finance can reconcile.
func IsTransitManifestWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsTransitManifestWithinAppetite3 reconciles transit manifest so finance can reconcile.
func IsTransitManifestWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsTransitManifestWithinTolerance2 enriches transit manifest after the broker amends the slip.
func IsTransitManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

