// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancemanifest

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads reinsurance manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceManifestByManifestNo returns every reinsurance manifest matching the manifest no.
func (s *Store) FindReinsuranceManifestByManifestNo(ctx context.Context, manifestNo string) ([]ReinsuranceManifest, error) {
	const q = `SELECT manifest_no, reinsurance_ref, contact_email, priority, sum_insured, settlement_date
		FROM qnm.reinsurance_manifest WHERE manifest_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceManifest
	for rows.Next() {
		var r ReinsuranceManifest
		if err := rows.Scan(&r.ManifestNo, &r.ReinsuranceRef, &r.ContactEmail, &r.Priority, &r.SumInsured, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceManifestByVesselName returns every reinsurance manifest matching the vessel name.
func (s *Store) FindReinsuranceManifestByVesselName(ctx context.Context, vesselName string) ([]ReinsuranceManifest, error) {
	const q = `SELECT manifest_no, reinsurance_ref, contact_email, priority, sum_insured, settlement_date
		FROM qnm.reinsurance_manifest WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceManifestByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceManifest
	for rows.Next() {
		var r ReinsuranceManifest
		if err := rows.Scan(&r.ManifestNo, &r.ReinsuranceRef, &r.ContactEmail, &r.Priority, &r.SumInsured, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

