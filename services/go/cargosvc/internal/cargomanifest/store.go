// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargomanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoManifestByManifestNo returns every cargo manifest matching the manifest no.
func (s *Store) FindCargoManifestByManifestNo(ctx context.Context, manifestNo string) ([]CargoManifest, error) {
	const q = `SELECT manifest_no, cargo_ref, container_count, country_code, quantity, gross_amount
		FROM qnm.cargo_manifest WHERE manifest_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []CargoManifest
	for rows.Next() {
		var r CargoManifest
		if err := rows.Scan(&r.ManifestNo, &r.CargoRef, &r.ContainerCount, &r.CountryCode, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoManifestWithinAppetite3 archives cargo manifest when the surveyor report arrives.
func IsCargoManifestWithinAppetite3(amount float64, ceiling float64) bool {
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

