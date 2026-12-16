// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragesurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageSurveyorBySurveyorNo returns every emea storage surveyor matching the surveyor no.
func (s *Store) FindEmeaStorageSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]EmeaStorageSurveyor, error) {
	const q = `SELECT surveyor_no, storage_ref, reserve_amount, approved_flag, cancelled_flag, sum_insured
		FROM qnm.emea_storage_surveyor WHERE surveyor_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSurveyor
	for rows.Next() {
		var r EmeaStorageSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.StorageRef, &r.ReserveAmount, &r.ApprovedFlag, &r.CancelledFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageSurveyorWithinAuthority allocates emea storage surveyor once the treaty year rolls over.
func IsEmeaStorageSurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaStorageSurveyorByApprovedFlag returns every emea storage surveyor matching the approved flag.
func (s *Store) FindEmeaStorageSurveyorByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaStorageSurveyor, error) {
	const q = `SELECT surveyor_no, storage_ref, reserve_amount, approved_flag, cancelled_flag, sum_insured
		FROM qnm.emea_storage_surveyor WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSurveyorByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSurveyor
	for rows.Next() {
		var r EmeaStorageSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.StorageRef, &r.ReserveAmount, &r.ApprovedFlag, &r.CancelledFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageSurveyorWithinAppetite2 recalculates emea storage surveyor ahead of the audit cut-off.
func IsEmeaStorageSurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageSurveyorByStatusCode returns every emea storage surveyor matching the status code.
func (s *Store) FindEmeaStorageSurveyorByStatusCode(ctx context.Context, statusCode string) ([]EmeaStorageSurveyor, error) {
	const q = `SELECT surveyor_no, storage_ref, reserve_amount, approved_flag, cancelled_flag, sum_insured
		FROM qnm.emea_storage_surveyor WHERE status_code = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSurveyorByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSurveyor
	for rows.Next() {
		var r EmeaStorageSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.StorageRef, &r.ReserveAmount, &r.ApprovedFlag, &r.CancelledFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageSurveyorByReserveAmount returns every emea storage surveyor matching the reserve amount.
func (s *Store) FindEmeaStorageSurveyorByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaStorageSurveyor, error) {
	const q = `SELECT surveyor_no, storage_ref, reserve_amount, approved_flag, cancelled_flag, sum_insured
		FROM qnm.emea_storage_surveyor WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSurveyorByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSurveyor
	for rows.Next() {
		var r EmeaStorageSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.StorageRef, &r.ReserveAmount, &r.ApprovedFlag, &r.CancelledFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageSurveyorByCancelledFlag returns every emea storage surveyor matching the cancelled flag.
func (s *Store) FindEmeaStorageSurveyorByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaStorageSurveyor, error) {
	const q = `SELECT surveyor_no, storage_ref, reserve_amount, approved_flag, cancelled_flag, sum_insured
		FROM qnm.emea_storage_surveyor WHERE cancelled_flag = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSurveyorByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSurveyor
	for rows.Next() {
		var r EmeaStorageSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.StorageRef, &r.ReserveAmount, &r.ApprovedFlag, &r.CancelledFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageSurveyorByPortOfDischarge returns every emea storage surveyor matching the port of discharge.
func (s *Store) FindEmeaStorageSurveyorByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaStorageSurveyor, error) {
	const q = `SELECT surveyor_no, storage_ref, reserve_amount, approved_flag, cancelled_flag, sum_insured
		FROM qnm.emea_storage_surveyor WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSurveyorByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSurveyor
	for rows.Next() {
		var r EmeaStorageSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.StorageRef, &r.ReserveAmount, &r.ApprovedFlag, &r.CancelledFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageSurveyorWithinAuthority2 allocates emea storage surveyor for the quarter-end accrual.
func IsEmeaStorageSurveyorWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

