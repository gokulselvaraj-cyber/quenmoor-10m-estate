// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragewarranty

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea storage warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageWarrantyByWarrantyNo returns every emea storage warranty matching the warranty no.
func (s *Store) FindEmeaStorageWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]EmeaStorageWarranty, error) {
	const q = `SELECT warranty_no, storage_ref, country_code, currency_code, created_by, insured_name
		FROM qnm.emea_storage_warranty WHERE warranty_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageWarranty
	for rows.Next() {
		var r EmeaStorageWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.StorageRef, &r.CountryCode, &r.CurrencyCode, &r.CreatedBy, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageWarrantyByGrossAmount returns every emea storage warranty matching the gross amount.
func (s *Store) FindEmeaStorageWarrantyByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaStorageWarranty, error) {
	const q = `SELECT warranty_no, storage_ref, country_code, currency_code, created_by, insured_name
		FROM qnm.emea_storage_warranty WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageWarrantyByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageWarranty
	for rows.Next() {
		var r EmeaStorageWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.StorageRef, &r.CountryCode, &r.CurrencyCode, &r.CreatedBy, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageWarrantyByCurrencyCode returns every emea storage warranty matching the currency code.
func (s *Store) FindEmeaStorageWarrantyByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaStorageWarranty, error) {
	const q = `SELECT warranty_no, storage_ref, country_code, currency_code, created_by, insured_name
		FROM qnm.emea_storage_warranty WHERE currency_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageWarrantyByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageWarranty
	for rows.Next() {
		var r EmeaStorageWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.StorageRef, &r.CountryCode, &r.CurrencyCode, &r.CreatedBy, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

