// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetmanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetManifestByManifestNo returns every fleet manifest matching the manifest no.
func (s *Store) FindFleetManifestByManifestNo(ctx context.Context, manifestNo string) ([]FleetManifest, error) {
	const q = `SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref
		FROM qnm.fleet_manifest WHERE manifest_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []FleetManifest
	for rows.Next() {
		var r FleetManifest
		if err := rows.Scan(&r.ManifestNo, &r.FleetRef, &r.SettlementDate, &r.Remarks, &r.ContactEmail, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetManifestByRemarks returns every fleet manifest matching the remarks.
func (s *Store) FindFleetManifestByRemarks(ctx context.Context, remarks string) ([]FleetManifest, error) {
	const q = `SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref
		FROM qnm.fleet_manifest WHERE remarks = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindFleetManifestByRemarks: %w", err)
	}
	defer rows.Close()
	var out []FleetManifest
	for rows.Next() {
		var r FleetManifest
		if err := rows.Scan(&r.ManifestNo, &r.FleetRef, &r.SettlementDate, &r.Remarks, &r.ContactEmail, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetManifestWithinAuthority2 enriches fleet manifest so finance can reconcile.
func IsFleetManifestWithinAuthority2(amount float64, ceiling float64) bool {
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

