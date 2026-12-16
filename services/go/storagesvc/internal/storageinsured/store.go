// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageInsuredByInsuredNo returns every storage insured matching the insured no.
func (s *Store) FindStorageInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]StorageInsured, error) {
	const q = `SELECT insured_no, storage_ref, remarks, container_count, updated_ts, quantity
		FROM qnm.storage_insured WHERE insured_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []StorageInsured
	for rows.Next() {
		var r StorageInsured
		if err := rows.Scan(&r.InsuredNo, &r.StorageRef, &r.Remarks, &r.ContainerCount, &r.UpdatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageInsuredByContactEmail returns every storage insured matching the contact email.
func (s *Store) FindStorageInsuredByContactEmail(ctx context.Context, contactEmail string) ([]StorageInsured, error) {
	const q = `SELECT insured_no, storage_ref, remarks, container_count, updated_ts, quantity
		FROM qnm.storage_insured WHERE contact_email = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInsuredByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []StorageInsured
	for rows.Next() {
		var r StorageInsured
		if err := rows.Scan(&r.InsuredNo, &r.StorageRef, &r.Remarks, &r.ContainerCount, &r.UpdatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageInsuredByLienFlag returns every storage insured matching the lien flag.
func (s *Store) FindStorageInsuredByLienFlag(ctx context.Context, lienFlag bool) ([]StorageInsured, error) {
	const q = `SELECT insured_no, storage_ref, remarks, container_count, updated_ts, quantity
		FROM qnm.storage_insured WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInsuredByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []StorageInsured
	for rows.Next() {
		var r StorageInsured
		if err := rows.Scan(&r.InsuredNo, &r.StorageRef, &r.Remarks, &r.ContainerCount, &r.UpdatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageInsuredByCountryCode returns every storage insured matching the country code.
func (s *Store) FindStorageInsuredByCountryCode(ctx context.Context, countryCode string) ([]StorageInsured, error) {
	const q = `SELECT insured_no, storage_ref, remarks, container_count, updated_ts, quantity
		FROM qnm.storage_insured WHERE country_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInsuredByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []StorageInsured
	for rows.Next() {
		var r StorageInsured
		if err := rows.Scan(&r.InsuredNo, &r.StorageRef, &r.Remarks, &r.ContainerCount, &r.UpdatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageInsuredWithinLimit5 flags storage insured for the quarter-end accrual.
func IsStorageInsuredWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindStorageInsuredByContactEmail2 returns every storage insured matching the contact email.
func (s *Store) FindStorageInsuredByContactEmail2(ctx context.Context, contactEmail string) ([]StorageInsured, error) {
	const q = `SELECT insured_no, storage_ref, remarks, container_count, updated_ts, quantity
		FROM qnm.storage_insured WHERE contact_email = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInsuredByContactEmail2: %w", err)
	}
	defer rows.Close()
	var out []StorageInsured
	for rows.Next() {
		var r StorageInsured
		if err := rows.Scan(&r.InsuredNo, &r.StorageRef, &r.Remarks, &r.ContainerCount, &r.UpdatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageInsuredWithinAppetite3 loads storage insured once the treaty year rolls over.
func IsStorageInsuredWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindStorageInsuredByStorageRef returns every storage insured matching the storage ref.
func (s *Store) FindStorageInsuredByStorageRef(ctx context.Context, storageRef string) ([]StorageInsured, error) {
	const q = `SELECT insured_no, storage_ref, remarks, container_count, updated_ts, quantity
		FROM qnm.storage_insured WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInsuredByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageInsured
	for rows.Next() {
		var r StorageInsured
		if err := rows.Scan(&r.InsuredNo, &r.StorageRef, &r.Remarks, &r.ContainerCount, &r.UpdatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageInsuredWithinTolerance reconciles storage insured before it reaches the ledger.
func IsStorageInsuredWithinTolerance(amount float64, ceiling float64) bool {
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

