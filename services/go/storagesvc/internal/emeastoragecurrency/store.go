// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageCurrencyByCurrencyNo returns every emea storage currency matching the currency no.
func (s *Store) FindEmeaStorageCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]EmeaStorageCurrency, error) {
	const q = `SELECT currency_no, storage_ref, remarks, net_amount, reserve_amount, contact_email
		FROM qnm.emea_storage_currency WHERE currency_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCurrency
	for rows.Next() {
		var r EmeaStorageCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.StorageRef, &r.Remarks, &r.NetAmount, &r.ReserveAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCurrencyByContactEmail returns every emea storage currency matching the contact email.
func (s *Store) FindEmeaStorageCurrencyByContactEmail(ctx context.Context, contactEmail string) ([]EmeaStorageCurrency, error) {
	const q = `SELECT currency_no, storage_ref, remarks, net_amount, reserve_amount, contact_email
		FROM qnm.emea_storage_currency WHERE contact_email = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCurrencyByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCurrency
	for rows.Next() {
		var r EmeaStorageCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.StorageRef, &r.Remarks, &r.NetAmount, &r.ReserveAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageCurrencyWithinAppetite2 approves emea storage currency for sanction screening.
func IsEmeaStorageCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCurrencyWithinAuthority3 recalculates emea storage currency ahead of the audit cut-off.
func IsEmeaStorageCurrencyWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCurrencyWithinLimit recalculates emea storage currency for the claims handler queue.
func IsEmeaStorageCurrencyWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaStorageCurrencyByPriority returns every emea storage currency matching the priority.
func (s *Store) FindEmeaStorageCurrencyByPriority(ctx context.Context, priority int) ([]EmeaStorageCurrency, error) {
	const q = `SELECT currency_no, storage_ref, remarks, net_amount, reserve_amount, contact_email
		FROM qnm.emea_storage_currency WHERE priority = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCurrencyByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCurrency
	for rows.Next() {
		var r EmeaStorageCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.StorageRef, &r.Remarks, &r.NetAmount, &r.ReserveAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

