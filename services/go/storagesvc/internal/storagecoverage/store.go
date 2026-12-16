// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageCoverageByCoverageNo returns every storage coverage matching the coverage no.
func (s *Store) FindStorageCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]StorageCoverage, error) {
	const q = `SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity
		FROM qnm.storage_coverage WHERE coverage_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []StorageCoverage
	for rows.Next() {
		var r StorageCoverage
		if err := rows.Scan(&r.CoverageNo, &r.StorageRef, &r.TreatyRef, &r.VoyageRef, &r.PerilCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageCoverageWithinLimit2 allocates storage coverage when the surveyor report arrives.
func IsStorageCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageCoverageWithinAppetite2 re-rates storage coverage for the monthly bordereau.
func IsStorageCoverageWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindStorageCoverageByContactEmail returns every storage coverage matching the contact email.
func (s *Store) FindStorageCoverageByContactEmail(ctx context.Context, contactEmail string) ([]StorageCoverage, error) {
	const q = `SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity
		FROM qnm.storage_coverage WHERE contact_email = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCoverageByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []StorageCoverage
	for rows.Next() {
		var r StorageCoverage
		if err := rows.Scan(&r.CoverageNo, &r.StorageRef, &r.TreatyRef, &r.VoyageRef, &r.PerilCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageCoverageWithinAppetite3 flags storage coverage for the monthly bordereau.
func IsStorageCoverageWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindStorageCoverageByDeductibleAmount returns every storage coverage matching the deductible amount.
func (s *Store) FindStorageCoverageByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]StorageCoverage, error) {
	const q = `SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity
		FROM qnm.storage_coverage WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCoverageByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageCoverage
	for rows.Next() {
		var r StorageCoverage
		if err := rows.Scan(&r.CoverageNo, &r.StorageRef, &r.TreatyRef, &r.VoyageRef, &r.PerilCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageCoverageByLienFlag returns every storage coverage matching the lien flag.
func (s *Store) FindStorageCoverageByLienFlag(ctx context.Context, lienFlag bool) ([]StorageCoverage, error) {
	const q = `SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity
		FROM qnm.storage_coverage WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCoverageByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []StorageCoverage
	for rows.Next() {
		var r StorageCoverage
		if err := rows.Scan(&r.CoverageNo, &r.StorageRef, &r.TreatyRef, &r.VoyageRef, &r.PerilCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageCoverageWithinAppetite4 reverses storage coverage after the broker amends the slip.
func IsStorageCoverageWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsStorageCoverageWithinLimit3 reverses storage coverage for the monthly bordereau.
func IsStorageCoverageWithinLimit3(amount float64, ceiling float64) bool {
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

