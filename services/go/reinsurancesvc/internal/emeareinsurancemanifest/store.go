// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancemanifest

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea reinsurance manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceManifestByManifestNo returns every emea reinsurance manifest matching the manifest no.
func (s *Store) FindEmeaReinsuranceManifestByManifestNo(ctx context.Context, manifestNo string) ([]EmeaReinsuranceManifest, error) {
	const q = `SELECT manifest_no, reinsurance_ref, deductible_amount, priority, settlement_date, insured_name
		FROM qnm.emea_reinsurance_manifest WHERE manifest_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceManifest
	for rows.Next() {
		var r EmeaReinsuranceManifest
		if err := rows.Scan(&r.ManifestNo, &r.ReinsuranceRef, &r.DeductibleAmount, &r.Priority, &r.SettlementDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceManifestByRatePct returns every emea reinsurance manifest matching the rate pct.
func (s *Store) FindEmeaReinsuranceManifestByRatePct(ctx context.Context, ratePct float64) ([]EmeaReinsuranceManifest, error) {
	const q = `SELECT manifest_no, reinsurance_ref, deductible_amount, priority, settlement_date, insured_name
		FROM qnm.emea_reinsurance_manifest WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceManifestByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceManifest
	for rows.Next() {
		var r EmeaReinsuranceManifest
		if err := rows.Scan(&r.ManifestNo, &r.ReinsuranceRef, &r.DeductibleAmount, &r.Priority, &r.SettlementDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceManifestByManifestNo2 returns every emea reinsurance manifest matching the manifest no.
func (s *Store) FindEmeaReinsuranceManifestByManifestNo2(ctx context.Context, manifestNo string) ([]EmeaReinsuranceManifest, error) {
	const q = `SELECT manifest_no, reinsurance_ref, deductible_amount, priority, settlement_date, insured_name
		FROM qnm.emea_reinsurance_manifest WHERE manifest_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceManifestByManifestNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceManifest
	for rows.Next() {
		var r EmeaReinsuranceManifest
		if err := rows.Scan(&r.ManifestNo, &r.ReinsuranceRef, &r.DeductibleAmount, &r.Priority, &r.SettlementDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

