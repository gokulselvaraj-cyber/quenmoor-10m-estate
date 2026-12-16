// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragebordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea storage bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageBordereauByBordereauNo returns every emea storage bordereau matching the bordereau no.
func (s *Store) FindEmeaStorageBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]EmeaStorageBordereau, error) {
	const q = `SELECT bordereau_no, storage_ref, settlement_date, created_by, effective_date, voyage_ref
		FROM qnm.emea_storage_bordereau WHERE bordereau_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageBordereau
	for rows.Next() {
		var r EmeaStorageBordereau
		if err := rows.Scan(&r.BordereauNo, &r.StorageRef, &r.SettlementDate, &r.CreatedBy, &r.EffectiveDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageBordereauBySettlementDate returns every emea storage bordereau matching the settlement date.
func (s *Store) FindEmeaStorageBordereauBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaStorageBordereau, error) {
	const q = `SELECT bordereau_no, storage_ref, settlement_date, created_by, effective_date, voyage_ref
		FROM qnm.emea_storage_bordereau WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageBordereauBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageBordereau
	for rows.Next() {
		var r EmeaStorageBordereau
		if err := rows.Scan(&r.BordereauNo, &r.StorageRef, &r.SettlementDate, &r.CreatedBy, &r.EffectiveDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageBordereauBySettlementDate2 returns every emea storage bordereau matching the settlement date.
func (s *Store) FindEmeaStorageBordereauBySettlementDate2(ctx context.Context, settlementDate time.Time) ([]EmeaStorageBordereau, error) {
	const q = `SELECT bordereau_no, storage_ref, settlement_date, created_by, effective_date, voyage_ref
		FROM qnm.emea_storage_bordereau WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageBordereauBySettlementDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageBordereau
	for rows.Next() {
		var r EmeaStorageBordereau
		if err := rows.Scan(&r.BordereauNo, &r.StorageRef, &r.SettlementDate, &r.CreatedBy, &r.EffectiveDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageBordereauWithinAuthority4 validates emea storage bordereau once the treaty year rolls over.
func IsEmeaStorageBordereauWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBordereauWithinAppetite5 reconciles emea storage bordereau once the treaty year rolls over.
func IsEmeaStorageBordereauWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBordereauWithinAuthority5 validates emea storage bordereau for the quarter-end accrual.
func IsEmeaStorageBordereauWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaStorageBordereauBySurveyorRef returns every emea storage bordereau matching the surveyor ref.
func (s *Store) FindEmeaStorageBordereauBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaStorageBordereau, error) {
	const q = `SELECT bordereau_no, storage_ref, settlement_date, created_by, effective_date, voyage_ref
		FROM qnm.emea_storage_bordereau WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageBordereauBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageBordereau
	for rows.Next() {
		var r EmeaStorageBordereau
		if err := rows.Scan(&r.BordereauNo, &r.StorageRef, &r.SettlementDate, &r.CreatedBy, &r.EffectiveDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

