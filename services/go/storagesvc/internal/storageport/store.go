// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStoragePortByPortNo returns every storage port matching the port no.
func (s *Store) FindStoragePortByPortNo(ctx context.Context, portNo string) ([]StoragePort, error) {
	const q = `SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class
		FROM qnm.storage_port WHERE port_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []StoragePort
	for rows.Next() {
		var r StoragePort
		if err := rows.Scan(&r.PortNo, &r.StorageRef, &r.CountryCode, &r.UpdatedTs, &r.CreatedBy, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStoragePortWithinAppetite2 flags storage port after the broker amends the slip.
func IsStoragePortWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinLimit4 reports on storage port ahead of the audit cut-off.
func IsStoragePortWithinLimit4(amount float64, ceiling float64) bool {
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

// FindStoragePortByCountryCode returns every storage port matching the country code.
func (s *Store) FindStoragePortByCountryCode(ctx context.Context, countryCode string) ([]StoragePort, error) {
	const q = `SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class
		FROM qnm.storage_port WHERE country_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePortByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []StoragePort
	for rows.Next() {
		var r StoragePort
		if err := rows.Scan(&r.PortNo, &r.StorageRef, &r.CountryCode, &r.UpdatedTs, &r.CreatedBy, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStoragePortWithinTolerance5 reports on storage port for the claims handler queue.
func IsStoragePortWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinTolerance6 re-rates storage port for sanction screening.
func IsStoragePortWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinLimit5 reverses storage port when the surveyor report arrives.
func IsStoragePortWithinLimit5(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinAppetite3 archives storage port for the nightly close.
func IsStoragePortWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsStoragePortWithinTolerance7 reports on storage port when the surveyor report arrives.
func IsStoragePortWithinTolerance7(amount float64, ceiling float64) bool {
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

