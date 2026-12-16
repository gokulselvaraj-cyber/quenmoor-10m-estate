// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea storage retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageRetrocessionByRetrocessionNo returns every emea storage retrocession matching the retrocession no.
func (s *Store) FindEmeaStorageRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]EmeaStorageRetrocession, error) {
	const q = `SELECT retrocession_no, storage_ref, status_code, settlement_date, remarks, surveyor_ref
		FROM qnm.emea_storage_retrocession WHERE retrocession_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRetrocession
	for rows.Next() {
		var r EmeaStorageRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.StorageRef, &r.StatusCode, &r.SettlementDate, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageRetrocessionWithinAppetite enriches emea storage retrocession for sanction screening.
func IsEmeaStorageRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRetrocessionWithinAuthority4 reports on emea storage retrocession after the broker amends the slip.
func IsEmeaStorageRetrocessionWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaStorageRetrocessionBySettlementDate returns every emea storage retrocession matching the settlement date.
func (s *Store) FindEmeaStorageRetrocessionBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaStorageRetrocession, error) {
	const q = `SELECT retrocession_no, storage_ref, status_code, settlement_date, remarks, surveyor_ref
		FROM qnm.emea_storage_retrocession WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRetrocessionBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRetrocession
	for rows.Next() {
		var r EmeaStorageRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.StorageRef, &r.StatusCode, &r.SettlementDate, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageRetrocessionWithinLimit3 archives emea storage retrocession after the broker amends the slip.
func IsEmeaStorageRetrocessionWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageRetrocessionBySurveyorRef returns every emea storage retrocession matching the surveyor ref.
func (s *Store) FindEmeaStorageRetrocessionBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaStorageRetrocession, error) {
	const q = `SELECT retrocession_no, storage_ref, status_code, settlement_date, remarks, surveyor_ref
		FROM qnm.emea_storage_retrocession WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRetrocessionBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRetrocession
	for rows.Next() {
		var r EmeaStorageRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.StorageRef, &r.StatusCode, &r.SettlementDate, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

