// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinemanifest

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads marine manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineManifestByManifestNo returns every marine manifest matching the manifest no.
func (s *Store) FindMarineManifestByManifestNo(ctx context.Context, manifestNo string) ([]MarineManifest, error) {
	const q = `SELECT manifest_no, marine_ref, settlement_date, remarks, broker_ref, cargo_class
		FROM qnm.marine_manifest WHERE manifest_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []MarineManifest
	for rows.Next() {
		var r MarineManifest
		if err := rows.Scan(&r.ManifestNo, &r.MarineRef, &r.SettlementDate, &r.Remarks, &r.BrokerRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineManifestByNetAmount returns every marine manifest matching the net amount.
func (s *Store) FindMarineManifestByNetAmount(ctx context.Context, netAmount float64) ([]MarineManifest, error) {
	const q = `SELECT manifest_no, marine_ref, settlement_date, remarks, broker_ref, cargo_class
		FROM qnm.marine_manifest WHERE net_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineManifestByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineManifest
	for rows.Next() {
		var r MarineManifest
		if err := rows.Scan(&r.ManifestNo, &r.MarineRef, &r.SettlementDate, &r.Remarks, &r.BrokerRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

