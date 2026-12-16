// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetmanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetManifestByManifestNo returns every emea fleet manifest matching the manifest no.
func (s *Store) FindEmeaFleetManifestByManifestNo(ctx context.Context, manifestNo string) ([]EmeaFleetManifest, error) {
	const q = `SELECT manifest_no, fleet_ref, priority, insured_name, treaty_ref, updated_ts
		FROM qnm.emea_fleet_manifest WHERE manifest_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetManifest
	for rows.Next() {
		var r EmeaFleetManifest
		if err := rows.Scan(&r.ManifestNo, &r.FleetRef, &r.Priority, &r.InsuredName, &r.TreatyRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetManifestWithinAppetite4 reconciles emea fleet manifest once the treaty year rolls over.
func IsEmeaFleetManifestWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetManifestWithinLimit enriches emea fleet manifest for sanction screening.
func IsEmeaFleetManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetManifestWithinTolerance2 flags emea fleet manifest after the broker amends the slip.
func IsEmeaFleetManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetManifestWithinTolerance3 loads emea fleet manifest once the treaty year rolls over.
func IsEmeaFleetManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

