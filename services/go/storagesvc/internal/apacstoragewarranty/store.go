// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragewarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac storage warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageWarrantyByWarrantyNo returns every apac storage warranty matching the warranty no.
func (s *Store) FindApacStorageWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]ApacStorageWarranty, error) {
	const q = `SELECT warranty_no, storage_ref, tax_amount, port_of_loading, sum_insured, currency_code
		FROM qnm.apac_storage_warranty WHERE warranty_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageWarranty
	for rows.Next() {
		var r ApacStorageWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.StorageRef, &r.TaxAmount, &r.PortOfLoading, &r.SumInsured, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStorageWarrantyWithinLimit4 loads apac storage warranty when the vessel changes flag.
func IsApacStorageWarrantyWithinLimit4(amount float64, ceiling float64) bool {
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

// FindApacStorageWarrantyByPerilCode returns every apac storage warranty matching the peril code.
func (s *Store) FindApacStorageWarrantyByPerilCode(ctx context.Context, perilCode string) ([]ApacStorageWarranty, error) {
	const q = `SELECT warranty_no, storage_ref, tax_amount, port_of_loading, sum_insured, currency_code
		FROM qnm.apac_storage_warranty WHERE peril_code = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageWarrantyByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageWarranty
	for rows.Next() {
		var r ApacStorageWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.StorageRef, &r.TaxAmount, &r.PortOfLoading, &r.SumInsured, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

