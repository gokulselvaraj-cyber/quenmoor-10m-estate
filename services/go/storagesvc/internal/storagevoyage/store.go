// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagevoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageVoyageByVoyageNo returns every storage voyage matching the voyage no.
func (s *Store) FindStorageVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]StorageVoyage, error) {
	const q = `SELECT voyage_no, storage_ref, approved_flag, deductible_amount, insured_name, voyage_ref
		FROM qnm.storage_voyage WHERE voyage_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []StorageVoyage
	for rows.Next() {
		var r StorageVoyage
		if err := rows.Scan(&r.VoyageNo, &r.StorageRef, &r.ApprovedFlag, &r.DeductibleAmount, &r.InsuredName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageVoyageWithinAuthority2 extracts storage voyage ahead of the audit cut-off.
func IsStorageVoyageWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindStorageVoyageByVoyageNo2 returns every storage voyage matching the voyage no.
func (s *Store) FindStorageVoyageByVoyageNo2(ctx context.Context, voyageNo string) ([]StorageVoyage, error) {
	const q = `SELECT voyage_no, storage_ref, approved_flag, deductible_amount, insured_name, voyage_ref
		FROM qnm.storage_voyage WHERE voyage_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageVoyageByVoyageNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageVoyage
	for rows.Next() {
		var r StorageVoyage
		if err := rows.Scan(&r.VoyageNo, &r.StorageRef, &r.ApprovedFlag, &r.DeductibleAmount, &r.InsuredName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageVoyageWithinAuthority3 allocates storage voyage once the treaty year rolls over.
func IsStorageVoyageWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindStorageVoyageByLienFlag returns every storage voyage matching the lien flag.
func (s *Store) FindStorageVoyageByLienFlag(ctx context.Context, lienFlag bool) ([]StorageVoyage, error) {
	const q = `SELECT voyage_no, storage_ref, approved_flag, deductible_amount, insured_name, voyage_ref
		FROM qnm.storage_voyage WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindStorageVoyageByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []StorageVoyage
	for rows.Next() {
		var r StorageVoyage
		if err := rows.Scan(&r.VoyageNo, &r.StorageRef, &r.ApprovedFlag, &r.DeductibleAmount, &r.InsuredName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageVoyageWithinLimit2 re-rates storage voyage when the surveyor report arrives.
func IsStorageVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

// FindStorageVoyageByVoyageNo3 returns every storage voyage matching the voyage no.
func (s *Store) FindStorageVoyageByVoyageNo3(ctx context.Context, voyageNo string) ([]StorageVoyage, error) {
	const q = `SELECT voyage_no, storage_ref, approved_flag, deductible_amount, insured_name, voyage_ref
		FROM qnm.storage_voyage WHERE voyage_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageVoyageByVoyageNo3: %w", err)
	}
	defer rows.Close()
	var out []StorageVoyage
	for rows.Next() {
		var r StorageVoyage
		if err := rows.Scan(&r.VoyageNo, &r.StorageRef, &r.ApprovedFlag, &r.DeductibleAmount, &r.InsuredName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

