// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectmanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectManifestByManifestNo returns every project manifest matching the manifest no.
func (s *Store) FindProjectManifestByManifestNo(ctx context.Context, manifestNo string) ([]ProjectManifest, error) {
	const q = `SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref
		FROM qnm.project_manifest WHERE manifest_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectManifest
	for rows.Next() {
		var r ProjectManifest
		if err := rows.Scan(&r.ManifestNo, &r.ProjectRef, &r.InsuredName, &r.SurveyorRef, &r.TaxAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectManifestByTaxAmount returns every project manifest matching the tax amount.
func (s *Store) FindProjectManifestByTaxAmount(ctx context.Context, taxAmount float64) ([]ProjectManifest, error) {
	const q = `SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref
		FROM qnm.project_manifest WHERE tax_amount = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectManifestByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ProjectManifest
	for rows.Next() {
		var r ProjectManifest
		if err := rows.Scan(&r.ManifestNo, &r.ProjectRef, &r.InsuredName, &r.SurveyorRef, &r.TaxAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectManifestByCountryCode returns every project manifest matching the country code.
func (s *Store) FindProjectManifestByCountryCode(ctx context.Context, countryCode string) ([]ProjectManifest, error) {
	const q = `SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref
		FROM qnm.project_manifest WHERE country_code = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindProjectManifestByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ProjectManifest
	for rows.Next() {
		var r ProjectManifest
		if err := rows.Scan(&r.ManifestNo, &r.ProjectRef, &r.InsuredName, &r.SurveyorRef, &r.TaxAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectManifestWithinTolerance2 validates project manifest for the quarter-end accrual.
func IsProjectManifestWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

