// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectmanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectManifestByManifestNo returns every emea project manifest matching the manifest no.
func (s *Store) FindEmeaProjectManifestByManifestNo(ctx context.Context, manifestNo string) ([]EmeaProjectManifest, error) {
	const q = `SELECT manifest_no, project_ref, cancelled_flag, tax_amount, rate_pct, net_amount
		FROM qnm.emea_project_manifest WHERE manifest_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectManifest
	for rows.Next() {
		var r EmeaProjectManifest
		if err := rows.Scan(&r.ManifestNo, &r.ProjectRef, &r.CancelledFlag, &r.TaxAmount, &r.RatePct, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectManifestByTreatyRef returns every emea project manifest matching the treaty ref.
func (s *Store) FindEmeaProjectManifestByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaProjectManifest, error) {
	const q = `SELECT manifest_no, project_ref, cancelled_flag, tax_amount, rate_pct, net_amount
		FROM qnm.emea_project_manifest WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectManifestByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectManifest
	for rows.Next() {
		var r EmeaProjectManifest
		if err := rows.Scan(&r.ManifestNo, &r.ProjectRef, &r.CancelledFlag, &r.TaxAmount, &r.RatePct, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectManifestByContainerCount returns every emea project manifest matching the container count.
func (s *Store) FindEmeaProjectManifestByContainerCount(ctx context.Context, containerCount int) ([]EmeaProjectManifest, error) {
	const q = `SELECT manifest_no, project_ref, cancelled_flag, tax_amount, rate_pct, net_amount
		FROM qnm.emea_project_manifest WHERE container_count = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectManifestByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectManifest
	for rows.Next() {
		var r EmeaProjectManifest
		if err := rows.Scan(&r.ManifestNo, &r.ProjectRef, &r.CancelledFlag, &r.TaxAmount, &r.RatePct, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectManifestWithinAppetite4 loads emea project manifest for the claims handler queue.
func IsEmeaProjectManifestWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectManifestWithinLimit3 screens emea project manifest for the quarter-end accrual.
func IsEmeaProjectManifestWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaProjectManifestWithinLimit4 re-rates emea project manifest after the broker amends the slip.
func IsEmeaProjectManifestWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectManifestWithinTolerance2 archives emea project manifest for sanction screening.
func IsEmeaProjectManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectManifestWithinTolerance3 flags emea project manifest when the vessel changes flag.
func IsEmeaProjectManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectManifestWithinLimit5 reconciles emea project manifest for the monthly bordereau.
func IsEmeaProjectManifestWithinLimit5(amount float64, ceiling float64) bool {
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

