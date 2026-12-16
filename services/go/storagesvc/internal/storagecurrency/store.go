// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads storage currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageCurrencyByCurrencyNo returns every storage currency matching the currency no.
func (s *Store) FindStorageCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]StorageCurrency, error) {
	const q = `SELECT currency_no, storage_ref, priority, status_code, contact_email, created_ts
		FROM qnm.storage_currency WHERE currency_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []StorageCurrency
	for rows.Next() {
		var r StorageCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.StorageRef, &r.Priority, &r.StatusCode, &r.ContactEmail, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageCurrencyBySettlementDate returns every storage currency matching the settlement date.
func (s *Store) FindStorageCurrencyBySettlementDate(ctx context.Context, settlementDate time.Time) ([]StorageCurrency, error) {
	const q = `SELECT currency_no, storage_ref, priority, status_code, contact_email, created_ts
		FROM qnm.storage_currency WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCurrencyBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []StorageCurrency
	for rows.Next() {
		var r StorageCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.StorageRef, &r.Priority, &r.StatusCode, &r.ContactEmail, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageCurrencyWithinTolerance2 allocates storage currency for the claims handler queue.
func IsStorageCurrencyWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

