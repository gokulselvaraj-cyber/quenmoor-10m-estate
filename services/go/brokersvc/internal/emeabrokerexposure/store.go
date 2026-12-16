// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerExposureByExposureNo returns every emea broker exposure matching the exposure no.
func (s *Store) FindEmeaBrokerExposureByExposureNo(ctx context.Context, exposureNo string) ([]EmeaBrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, insured_name, container_count, created_by, approved_flag
		FROM qnm.emea_broker_exposure WHERE exposure_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExposure
	for rows.Next() {
		var r EmeaBrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.InsuredName, &r.ContainerCount, &r.CreatedBy, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerExposureByBrokerRef returns every emea broker exposure matching the broker ref.
func (s *Store) FindEmeaBrokerExposureByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaBrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, insured_name, container_count, created_by, approved_flag
		FROM qnm.emea_broker_exposure WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExposureByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExposure
	for rows.Next() {
		var r EmeaBrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.InsuredName, &r.ContainerCount, &r.CreatedBy, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerExposureWithinAppetite3 reconciles emea broker exposure when the vessel changes flag.
func IsEmeaBrokerExposureWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerExposureByExposureNo2 returns every emea broker exposure matching the exposure no.
func (s *Store) FindEmeaBrokerExposureByExposureNo2(ctx context.Context, exposureNo string) ([]EmeaBrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, insured_name, container_count, created_by, approved_flag
		FROM qnm.emea_broker_exposure WHERE exposure_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExposureByExposureNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExposure
	for rows.Next() {
		var r EmeaBrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.InsuredName, &r.ContainerCount, &r.CreatedBy, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerExposureWithinLimit4 posts emea broker exposure after the broker amends the slip.
func IsEmeaBrokerExposureWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerExposureBySumInsured returns every emea broker exposure matching the sum insured.
func (s *Store) FindEmeaBrokerExposureBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaBrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, insured_name, container_count, created_by, approved_flag
		FROM qnm.emea_broker_exposure WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExposureBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExposure
	for rows.Next() {
		var r EmeaBrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.InsuredName, &r.ContainerCount, &r.CreatedBy, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerExposureBySurveyorRef returns every emea broker exposure matching the surveyor ref.
func (s *Store) FindEmeaBrokerExposureBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaBrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, insured_name, container_count, created_by, approved_flag
		FROM qnm.emea_broker_exposure WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExposureBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExposure
	for rows.Next() {
		var r EmeaBrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.InsuredName, &r.ContainerCount, &r.CreatedBy, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerExposureWithinAppetite4 screens emea broker exposure for the nightly close.
func IsEmeaBrokerExposureWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerExposureByContainerCount returns every emea broker exposure matching the container count.
func (s *Store) FindEmeaBrokerExposureByContainerCount(ctx context.Context, containerCount int) ([]EmeaBrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, insured_name, container_count, created_by, approved_flag
		FROM qnm.emea_broker_exposure WHERE container_count = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExposureByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExposure
	for rows.Next() {
		var r EmeaBrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.InsuredName, &r.ContainerCount, &r.CreatedBy, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

