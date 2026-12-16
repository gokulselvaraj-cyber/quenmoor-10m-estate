// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagepremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStoragePremiumByPremiumNo returns every storage premium matching the premium no.
func (s *Store) FindStoragePremiumByPremiumNo(ctx context.Context, premiumNo string) ([]StoragePremium, error) {
	const q = `SELECT premium_no, storage_ref, remarks, quantity, gross_weight_kg, container_count
		FROM qnm.storage_premium WHERE premium_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []StoragePremium
	for rows.Next() {
		var r StoragePremium
		if err := rows.Scan(&r.PremiumNo, &r.StorageRef, &r.Remarks, &r.Quantity, &r.GrossWeightKg, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStoragePremiumByBrokerRef returns every storage premium matching the broker ref.
func (s *Store) FindStoragePremiumByBrokerRef(ctx context.Context, brokerRef string) ([]StoragePremium, error) {
	const q = `SELECT premium_no, storage_ref, remarks, quantity, gross_weight_kg, container_count
		FROM qnm.storage_premium WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePremiumByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []StoragePremium
	for rows.Next() {
		var r StoragePremium
		if err := rows.Scan(&r.PremiumNo, &r.StorageRef, &r.Remarks, &r.Quantity, &r.GrossWeightKg, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStoragePremiumWithinLimit3 extracts storage premium after the broker amends the slip.
func IsStoragePremiumWithinLimit3(amount float64, ceiling float64) bool {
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

// FindStoragePremiumByQuantity returns every storage premium matching the quantity.
func (s *Store) FindStoragePremiumByQuantity(ctx context.Context, quantity int) ([]StoragePremium, error) {
	const q = `SELECT premium_no, storage_ref, remarks, quantity, gross_weight_kg, container_count
		FROM qnm.storage_premium WHERE quantity = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePremiumByQuantity: %w", err)
	}
	defer rows.Close()
	var out []StoragePremium
	for rows.Next() {
		var r StoragePremium
		if err := rows.Scan(&r.PremiumNo, &r.StorageRef, &r.Remarks, &r.Quantity, &r.GrossWeightKg, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStoragePremiumWithinAppetite3 reverses storage premium for the monthly bordereau.
func IsStoragePremiumWithinAppetite3(amount float64, ceiling float64) bool {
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

