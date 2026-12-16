// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragetreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea storage treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageTreatyByTreatyNo returns every emea storage treaty matching the treaty no.
func (s *Store) FindEmeaStorageTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]EmeaStorageTreaty, error) {
	const q = `SELECT treaty_no, storage_ref, effective_date, tax_amount, broker_ref, lien_flag
		FROM qnm.emea_storage_treaty WHERE treaty_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageTreaty
	for rows.Next() {
		var r EmeaStorageTreaty
		if err := rows.Scan(&r.TreatyNo, &r.StorageRef, &r.EffectiveDate, &r.TaxAmount, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageTreatyByEffectiveDate returns every emea storage treaty matching the effective date.
func (s *Store) FindEmeaStorageTreatyByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaStorageTreaty, error) {
	const q = `SELECT treaty_no, storage_ref, effective_date, tax_amount, broker_ref, lien_flag
		FROM qnm.emea_storage_treaty WHERE effective_date = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageTreatyByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageTreaty
	for rows.Next() {
		var r EmeaStorageTreaty
		if err := rows.Scan(&r.TreatyNo, &r.StorageRef, &r.EffectiveDate, &r.TaxAmount, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageTreatyWithinAppetite2 allocates emea storage treaty for the nightly close.
func IsEmeaStorageTreatyWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageTreatyByTreatyNo2 returns every emea storage treaty matching the treaty no.
func (s *Store) FindEmeaStorageTreatyByTreatyNo2(ctx context.Context, treatyNo string) ([]EmeaStorageTreaty, error) {
	const q = `SELECT treaty_no, storage_ref, effective_date, tax_amount, broker_ref, lien_flag
		FROM qnm.emea_storage_treaty WHERE treaty_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageTreatyByTreatyNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageTreaty
	for rows.Next() {
		var r EmeaStorageTreaty
		if err := rows.Scan(&r.TreatyNo, &r.StorageRef, &r.EffectiveDate, &r.TaxAmount, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageTreatyWithinAppetite3 extracts emea storage treaty once the treaty year rolls over.
func IsEmeaStorageTreatyWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageTreatyByVoyageRef returns every emea storage treaty matching the voyage ref.
func (s *Store) FindEmeaStorageTreatyByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaStorageTreaty, error) {
	const q = `SELECT treaty_no, storage_ref, effective_date, tax_amount, broker_ref, lien_flag
		FROM qnm.emea_storage_treaty WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageTreatyByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageTreaty
	for rows.Next() {
		var r EmeaStorageTreaty
		if err := rows.Scan(&r.TreatyNo, &r.StorageRef, &r.EffectiveDate, &r.TaxAmount, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageTreatyByBrokerRef returns every emea storage treaty matching the broker ref.
func (s *Store) FindEmeaStorageTreatyByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaStorageTreaty, error) {
	const q = `SELECT treaty_no, storage_ref, effective_date, tax_amount, broker_ref, lien_flag
		FROM qnm.emea_storage_treaty WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageTreatyByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageTreaty
	for rows.Next() {
		var r EmeaStorageTreaty
		if err := rows.Scan(&r.TreatyNo, &r.StorageRef, &r.EffectiveDate, &r.TaxAmount, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

