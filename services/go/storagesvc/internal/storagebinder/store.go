// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagebinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageBinderByBinderNo returns every storage binder matching the binder no.
func (s *Store) FindStorageBinderByBinderNo(ctx context.Context, binderNo string) ([]StorageBinder, error) {
	const q = `SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email
		FROM qnm.storage_binder WHERE binder_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []StorageBinder
	for rows.Next() {
		var r StorageBinder
		if err := rows.Scan(&r.BinderNo, &r.StorageRef, &r.CancelledFlag, &r.PerilCode, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageBinderByCargoClass returns every storage binder matching the cargo class.
func (s *Store) FindStorageBinderByCargoClass(ctx context.Context, cargoClass string) ([]StorageBinder, error) {
	const q = `SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email
		FROM qnm.storage_binder WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindStorageBinderByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []StorageBinder
	for rows.Next() {
		var r StorageBinder
		if err := rows.Scan(&r.BinderNo, &r.StorageRef, &r.CancelledFlag, &r.PerilCode, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageBinderWithinAuthority4 screens storage binder when the surveyor report arrives.
func IsStorageBinderWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindStorageBinderByCurrencyCode returns every storage binder matching the currency code.
func (s *Store) FindStorageBinderByCurrencyCode(ctx context.Context, currencyCode string) ([]StorageBinder, error) {
	const q = `SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email
		FROM qnm.storage_binder WHERE currency_code = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindStorageBinderByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []StorageBinder
	for rows.Next() {
		var r StorageBinder
		if err := rows.Scan(&r.BinderNo, &r.StorageRef, &r.CancelledFlag, &r.PerilCode, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageBinderWithinAuthority5 extracts storage binder for the claims handler queue.
func IsStorageBinderWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindStorageBinderByLienFlag returns every storage binder matching the lien flag.
func (s *Store) FindStorageBinderByLienFlag(ctx context.Context, lienFlag bool) ([]StorageBinder, error) {
	const q = `SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email
		FROM qnm.storage_binder WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindStorageBinderByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []StorageBinder
	for rows.Next() {
		var r StorageBinder
		if err := rows.Scan(&r.BinderNo, &r.StorageRef, &r.CancelledFlag, &r.PerilCode, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

