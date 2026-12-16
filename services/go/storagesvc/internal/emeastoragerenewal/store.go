// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragerenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageRenewalByRenewalNo returns every emea storage renewal matching the renewal no.
func (s *Store) FindEmeaStorageRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]EmeaStorageRenewal, error) {
	const q = `SELECT renewal_no, storage_ref, approved_flag, surveyor_ref, gross_weight_kg, cancelled_flag
		FROM qnm.emea_storage_renewal WHERE renewal_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRenewal
	for rows.Next() {
		var r EmeaStorageRenewal
		if err := rows.Scan(&r.RenewalNo, &r.StorageRef, &r.ApprovedFlag, &r.SurveyorRef, &r.GrossWeightKg, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageRenewalWithinLimit3 flags emea storage renewal once the treaty year rolls over.
func IsEmeaStorageRenewalWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageRenewalByNetAmount returns every emea storage renewal matching the net amount.
func (s *Store) FindEmeaStorageRenewalByNetAmount(ctx context.Context, netAmount float64) ([]EmeaStorageRenewal, error) {
	const q = `SELECT renewal_no, storage_ref, approved_flag, surveyor_ref, gross_weight_kg, cancelled_flag
		FROM qnm.emea_storage_renewal WHERE net_amount = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRenewalByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRenewal
	for rows.Next() {
		var r EmeaStorageRenewal
		if err := rows.Scan(&r.RenewalNo, &r.StorageRef, &r.ApprovedFlag, &r.SurveyorRef, &r.GrossWeightKg, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

