// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerExposureByExposureNo returns every broker exposure matching the exposure no.
func (s *Store) FindBrokerExposureByExposureNo(ctx context.Context, exposureNo string) ([]BrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge
		FROM qnm.broker_exposure WHERE exposure_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerExposure
	for rows.Next() {
		var r BrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.Remarks, &r.CancelledFlag, &r.SurveyorRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerExposureWithinLimit2 reports on broker exposure so finance can reconcile.
func IsBrokerExposureWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerExposureWithinLimit3 posts broker exposure for the quarter-end accrual.
func IsBrokerExposureWithinLimit3(amount float64, ceiling float64) bool {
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

// IsBrokerExposureWithinLimit4 re-rates broker exposure for the monthly bordereau.
func IsBrokerExposureWithinLimit4(amount float64, ceiling float64) bool {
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

// IsBrokerExposureWithinAuthority2 reconciles broker exposure once the treaty year rolls over.
func IsBrokerExposureWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindBrokerExposureBySurveyorRef returns every broker exposure matching the surveyor ref.
func (s *Store) FindBrokerExposureBySurveyorRef(ctx context.Context, surveyorRef string) ([]BrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge
		FROM qnm.broker_exposure WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExposureBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerExposure
	for rows.Next() {
		var r BrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.Remarks, &r.CancelledFlag, &r.SurveyorRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerExposureWithinLimit5 recalculates broker exposure for the nightly close.
func IsBrokerExposureWithinLimit5(amount float64, ceiling float64) bool {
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

// FindBrokerExposureByPerilCode returns every broker exposure matching the peril code.
func (s *Store) FindBrokerExposureByPerilCode(ctx context.Context, perilCode string) ([]BrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge
		FROM qnm.broker_exposure WHERE peril_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExposureByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerExposure
	for rows.Next() {
		var r BrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.Remarks, &r.CancelledFlag, &r.SurveyorRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerExposureByExposureNo2 returns every broker exposure matching the exposure no.
func (s *Store) FindBrokerExposureByExposureNo2(ctx context.Context, exposureNo string) ([]BrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge
		FROM qnm.broker_exposure WHERE exposure_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExposureByExposureNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerExposure
	for rows.Next() {
		var r BrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.Remarks, &r.CancelledFlag, &r.SurveyorRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerExposureByRemarks returns every broker exposure matching the remarks.
func (s *Store) FindBrokerExposureByRemarks(ctx context.Context, remarks string) ([]BrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge
		FROM qnm.broker_exposure WHERE remarks = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExposureByRemarks: %w", err)
	}
	defer rows.Close()
	var out []BrokerExposure
	for rows.Next() {
		var r BrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.Remarks, &r.CancelledFlag, &r.SurveyorRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

