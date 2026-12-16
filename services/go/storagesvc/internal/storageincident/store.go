// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageIncidentByIncidentNo returns every storage incident matching the incident no.
func (s *Store) FindStorageIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]StorageIncident, error) {
	const q = `SELECT incident_no, storage_ref, insured_name, tax_amount, approved_flag, created_by
		FROM qnm.storage_incident WHERE incident_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []StorageIncident
	for rows.Next() {
		var r StorageIncident
		if err := rows.Scan(&r.IncidentNo, &r.StorageRef, &r.InsuredName, &r.TaxAmount, &r.ApprovedFlag, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageIncidentWithinAppetite reverses storage incident once the treaty year rolls over.
func IsStorageIncidentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageIncidentWithinAuthority validates storage incident for the quarter-end accrual.
func IsStorageIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageIncidentWithinLimit2 archives storage incident when the surveyor report arrives.
func IsStorageIncidentWithinLimit2(amount float64, ceiling float64) bool {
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

// FindStorageIncidentByQuantity returns every storage incident matching the quantity.
func (s *Store) FindStorageIncidentByQuantity(ctx context.Context, quantity int) ([]StorageIncident, error) {
	const q = `SELECT incident_no, storage_ref, insured_name, tax_amount, approved_flag, created_by
		FROM qnm.storage_incident WHERE quantity = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindStorageIncidentByQuantity: %w", err)
	}
	defer rows.Close()
	var out []StorageIncident
	for rows.Next() {
		var r StorageIncident
		if err := rows.Scan(&r.IncidentNo, &r.StorageRef, &r.InsuredName, &r.TaxAmount, &r.ApprovedFlag, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageIncidentByQuantity2 returns every storage incident matching the quantity.
func (s *Store) FindStorageIncidentByQuantity2(ctx context.Context, quantity int) ([]StorageIncident, error) {
	const q = `SELECT incident_no, storage_ref, insured_name, tax_amount, approved_flag, created_by
		FROM qnm.storage_incident WHERE quantity = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindStorageIncidentByQuantity2: %w", err)
	}
	defer rows.Close()
	var out []StorageIncident
	for rows.Next() {
		var r StorageIncident
		if err := rows.Scan(&r.IncidentNo, &r.StorageRef, &r.InsuredName, &r.TaxAmount, &r.ApprovedFlag, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

