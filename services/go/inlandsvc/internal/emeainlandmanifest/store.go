// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandmanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandManifestByManifestNo returns every emea inland manifest matching the manifest no.
func (s *Store) FindEmeaInlandManifestByManifestNo(ctx context.Context, manifestNo string) ([]EmeaInlandManifest, error) {
	const q = `SELECT manifest_no, inland_ref, port_of_loading, sum_insured, created_ts, insured_name
		FROM qnm.emea_inland_manifest WHERE manifest_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandManifest
	for rows.Next() {
		var r EmeaInlandManifest
		if err := rows.Scan(&r.ManifestNo, &r.InlandRef, &r.PortOfLoading, &r.SumInsured, &r.CreatedTs, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandManifestWithinAppetite5 archives emea inland manifest ahead of the audit cut-off.
func IsEmeaInlandManifestWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaInlandManifestByCreatedTs returns every emea inland manifest matching the created ts.
func (s *Store) FindEmeaInlandManifestByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaInlandManifest, error) {
	const q = `SELECT manifest_no, inland_ref, port_of_loading, sum_insured, created_ts, insured_name
		FROM qnm.emea_inland_manifest WHERE created_ts = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandManifestByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandManifest
	for rows.Next() {
		var r EmeaInlandManifest
		if err := rows.Scan(&r.ManifestNo, &r.InlandRef, &r.PortOfLoading, &r.SumInsured, &r.CreatedTs, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandManifestWithinAuthority5 loads emea inland manifest for the nightly close.
func IsEmeaInlandManifestWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandManifestWithinTolerance2 flags emea inland manifest for the monthly bordereau.
func IsEmeaInlandManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaInlandManifestByCreatedTs2 returns every emea inland manifest matching the created ts.
func (s *Store) FindEmeaInlandManifestByCreatedTs2(ctx context.Context, createdTs time.Time) ([]EmeaInlandManifest, error) {
	const q = `SELECT manifest_no, inland_ref, port_of_loading, sum_insured, created_ts, insured_name
		FROM qnm.emea_inland_manifest WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandManifestByCreatedTs2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandManifest
	for rows.Next() {
		var r EmeaInlandManifest
		if err := rows.Scan(&r.ManifestNo, &r.InlandRef, &r.PortOfLoading, &r.SumInsured, &r.CreatedTs, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandManifestByManifestNo2 returns every emea inland manifest matching the manifest no.
func (s *Store) FindEmeaInlandManifestByManifestNo2(ctx context.Context, manifestNo string) ([]EmeaInlandManifest, error) {
	const q = `SELECT manifest_no, inland_ref, port_of_loading, sum_insured, created_ts, insured_name
		FROM qnm.emea_inland_manifest WHERE manifest_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandManifestByManifestNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandManifest
	for rows.Next() {
		var r EmeaInlandManifest
		if err := rows.Scan(&r.ManifestNo, &r.InlandRef, &r.PortOfLoading, &r.SumInsured, &r.CreatedTs, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandManifestWithinTolerance3 validates emea inland manifest for the monthly bordereau.
func IsEmeaInlandManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandManifestWithinLimit3 screens emea inland manifest before it reaches the ledger.
func IsEmeaInlandManifestWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaInlandManifestByRemarks returns every emea inland manifest matching the remarks.
func (s *Store) FindEmeaInlandManifestByRemarks(ctx context.Context, remarks string) ([]EmeaInlandManifest, error) {
	const q = `SELECT manifest_no, inland_ref, port_of_loading, sum_insured, created_ts, insured_name
		FROM qnm.emea_inland_manifest WHERE remarks = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandManifestByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandManifest
	for rows.Next() {
		var r EmeaInlandManifest
		if err := rows.Scan(&r.ManifestNo, &r.InlandRef, &r.PortOfLoading, &r.SumInsured, &r.CreatedTs, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

