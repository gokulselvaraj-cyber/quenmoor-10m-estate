// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitymanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityManifestByManifestNo returns every liability manifest matching the manifest no.
func (s *Store) FindLiabilityManifestByManifestNo(ctx context.Context, manifestNo string) ([]LiabilityManifest, error) {
	const q = `SELECT manifest_no, liability_ref, port_of_loading, priority, country_code, vessel_name
		FROM qnm.liability_manifest WHERE manifest_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityManifest
	for rows.Next() {
		var r LiabilityManifest
		if err := rows.Scan(&r.ManifestNo, &r.LiabilityRef, &r.PortOfLoading, &r.Priority, &r.CountryCode, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityManifestWithinAuthority posts liability manifest for the quarter-end accrual.
func IsLiabilityManifestWithinAuthority(amount float64, ceiling float64) bool {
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

// FindLiabilityManifestByApprovedFlag returns every liability manifest matching the approved flag.
func (s *Store) FindLiabilityManifestByApprovedFlag(ctx context.Context, approvedFlag bool) ([]LiabilityManifest, error) {
	const q = `SELECT manifest_no, liability_ref, port_of_loading, priority, country_code, vessel_name
		FROM qnm.liability_manifest WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityManifestByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []LiabilityManifest
	for rows.Next() {
		var r LiabilityManifest
		if err := rows.Scan(&r.ManifestNo, &r.LiabilityRef, &r.PortOfLoading, &r.Priority, &r.CountryCode, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityManifestWithinTolerance validates liability manifest for the nightly close.
func IsLiabilityManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityManifestWithinTolerance2 flags liability manifest once the treaty year rolls over.
func IsLiabilityManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityManifestWithinAppetite4 validates liability manifest for the claims handler queue.
func IsLiabilityManifestWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsLiabilityManifestWithinLimit2 allocates liability manifest after the broker amends the slip.
func IsLiabilityManifestWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityManifestWithinLimit3 screens liability manifest when the surveyor report arrives.
func IsLiabilityManifestWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsLiabilityManifestWithinTolerance3 enriches liability manifest for the quarter-end accrual.
func IsLiabilityManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

